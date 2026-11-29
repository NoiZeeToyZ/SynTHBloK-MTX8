#pragma once
// NoiZee ToyZ DEMO (Nov 28 2026, Nick): the free demo plugin (slug NoiZeeToyZDemo) is the paid modules' own code,
// unchanged, built with -DNZT_DEMO. Every module is wrapped here, so no module file needs demo code:
//  - RANDOM MUTES: each module's AUDIO outputs (the orange-ring jacks, src/JackRings.hpp) drop out for 2.2-4.1 s at
//    random times, 75-150 s apart, first one 20-45 s after it loads. Every module rolls its own times and fades
//    (12-40 ms, no click), so the mutes never land on the beat and can't be cut out on a grid (Nick: "off beat so
//    they are hard to edit"). CV / gate / clock outputs are never touched, so sequencing keeps running.
//  - NO SAVING: the module's knobs and data only last while Rack stays open. toJson() tucks them under "nztDemo" with
//    this Rack session's random key, and fromJson() takes them back only when the key matches: undo, duplicate,
//    copy / paste and re-opening a patch in the same session work (Gemini review: stripping them broke Ctrl+Z), but
//    after a Rack restart (or on another computer) the module loads at its defaults.
//  - a small "DEMO" mark on the panel; it lights up as "DEMO MUTE" during a mute, so nobody takes it for a crash
//    (Gemini review).
// The sound itself is exactly the paid module's: the mute only multiplies the finished output by 0..1.
// Included at the END of plugin.hpp (only when NZT_DEMO is set), after rack.hpp and before any module code.
#include <rack.hpp>
#include <vector>
#include <cstdlib>
#include "JackRings.hpp"

namespace nzt_demo {

struct Mutes {
    uint64_t s = 0;
    double t = 0, next = 0, len = 0;
    float fade = 0.02f, g = 1.f;
    bool ready = false;
    std::vector<int> outs;   // audio output ids of this module
    // NZT_DEMO_TEST (env, tools/demo_test.sh only): the first mute comes after 4-6 s and each mute is logged with the
    // loudest output sample seen during it (must be 0) and just before it. It can only make the limits come sooner.
    bool test = false;
    float peakIn = 0.f, peakBefore = 0.f;

    double uni(double lo, double hi) {   // xorshift64*, seeded per module from Rack's random
        s ^= s >> 12; s ^= s << 25; s ^= s >> 27;
        return lo + (hi - lo) * ((s * 2685821657736338717ULL) >> 11) * (1.0 / 9007199254740992.0);
    }
    void start(engine::Module* m) {
        ready = true;
        s = random::u64() | 1;
        test = std::getenv("NZT_DEMO_TEST") != NULL;
        next = test ? uni(4, 6) : uni(20, 45);
        len = uni(2.2, 4.1);
        fade = (float) uni(0.012, 0.04);
        if (m->model)
            for (int i = 0; i < (int) m->outputs.size(); i++)
                if (jackrings::kindOf(m->model->slug, true, i) == jackrings::AUDIO_OUT) outs.push_back(i);
        if (test) INFO("NZT DEMO %s: %d audio outputs, first mute at %.2f s", m->model ? m->model->slug.c_str() : "?", (int) outs.size(), next);
    }
    void measure(engine::Module* m, bool muted) {   // test only: the loudest output during / before the mute
        float pk = 0.f;
        for (int id : outs) for (int c = 0; c < m->outputs[id].getChannels(); c++) pk = std::max(pk, std::fabs(m->outputs[id].getVoltage(c)));
        if (muted) peakIn = std::max(peakIn, pk); else peakBefore = std::max(peakBefore, pk);
    }
    void apply(engine::Module* m, float dt) {
        if (!ready) start(m);
        t += dt;
        if (t >= next + len) {   // this mute is over: roll the next one
            if (test) {
                INFO("NZT DEMO %s: mute %.2f-%.2f s (fade %.0f ms), peak during %.4f V, before %.4f V", m->model ? m->model->slug.c_str() : "?",
                     next, next + len, fade * 1000.f, peakIn, peakBefore);
                peakIn = peakBefore = 0.f;
            }
            next = t + uni(75, 150);
            len = uni(2.2, 4.1);
            fade = (float) uni(0.012, 0.04);
        }
        float target = (t >= next && t < next + len) ? 0.f : 1.f;
        float step = dt / fade;
        g = target < g ? std::max(target, g - step) : std::min(target, g + step);
        if (g < 1.f) {
            for (int id : outs) {
                engine::Output& o = m->outputs[id];
                int ch = o.getChannels();
                for (int c = 0; c < ch; c++) o.setVoltage(o.getVoltage(c) * g, c);
            }
        }
        if (test) measure(m, g <= 0.f);
    }
};

// this Rack session's key (one per plugin load): settings saved in this session load back only in this session
inline const std::string& sessionKey() {
    static const std::string k = string::f("%016llx", (unsigned long long) random::u64());
    return k;
}

struct State {   // what the panel widget reads (a cross-cast from the module, whatever its own type)
    Mutes mutes;
    virtual ~State() {}
};

template <class M>
struct Module : M, State {
    bool jsonChecked = false;
    void process(const typename M::ProcessArgs& args) override {
        M::process(args);
        mutes.apply(this, args.sampleTime);
        if (mutes.test && !jsonChecked && mutes.t > 8.0) {   // test only: what a save of this module would hold
            jsonChecked = true;
            json_t* j = toJson();
            std::string keys;
            const char* k; json_t* v;
            json_object_foreach(j, k, v) { keys += k; keys += ","; }
            json_decref(j);
            plugin::Model* md = static_cast<engine::Module*>(this)->model;   // (MTX-DRUM has its own model(int))
            INFO("NZT DEMO %s: save keys %s", md ? md->slug.c_str() : "?", keys.c_str());
        }
    }
    json_t* toJson() override {   // knobs + data go under "nztDemo" with this session's key (see the top)
        json_t* j = M::toJson();
        json_t* keep = json_object();
        json_object_set_new(keep, "s", json_string(sessionKey().c_str()));
        if (json_t* p = json_object_get(j, "params")) json_object_set(keep, "params", p);
        if (json_t* d = json_object_get(j, "data")) json_object_set(keep, "data", d);
        json_object_del(j, "params");
        json_object_del(j, "data");
        json_object_set_new(j, "nztDemo", keep);
        return j;
    }
    void fromJson(json_t* rootJ) override {
        json_t* c = json_deep_copy(rootJ);
        json_object_del(c, "params");   // never from the top level (a hand-edited patch)
        json_object_del(c, "data");
        json_t* keep = json_object_get(c, "nztDemo");
        json_t* key = keep ? json_object_get(keep, "s") : NULL;
        if (key && json_is_string(key) && sessionKey() == json_string_value(key)) {
            if (json_t* p = json_object_get(keep, "params")) json_object_set(c, "params", p);
            if (json_t* d = json_object_get(keep, "data")) json_object_set(c, "data", d);
        }
        json_object_del(c, "nztDemo");
        M::fromJson(c);
        json_decref(c);
    }
};

template <class W>
struct Widget : W {
    using W::W;
    void draw(const typename W::DrawArgs& args) override {
        W::draw(args);
        std::shared_ptr<window::Font> font = APP->window->uiFont;
        if (!font || font->handle < 0) return;
        nvgFontFaceId(args.vg, font->handle);
        State* st = dynamic_cast<State*>(this->module);
        bool muted = st && st->mutes.g < 1.f;
        nvgFontSize(args.vg, muted ? 11.f : 10.f);
        nvgTextAlign(args.vg, NVG_ALIGN_CENTER | NVG_ALIGN_BOTTOM);
        nvgFillColor(args.vg, muted ? nvgRGB(0xff, 0xd0, 0x40) : nvgRGBA(0xff, 0x7a, 0x00, 0xd0));
        nvgText(args.vg, this->box.size.x * 0.5f, this->box.size.y - 2.f, muted ? "DEMO MUTE" : "DEMO", NULL);
    }
};

template <class TModule, class TModuleWidget>
plugin::Model* createDemoModel(const std::string& slug) {
    return rack::createModel<Module<TModule>, Widget<TModuleWidget>>(slug);
}

}  // namespace nzt_demo

// every module file's createModel<...>("Slug") now makes the wrapped demo model
#define createModel nzt_demo::createDemoModel
