// Epsilon Subtractive — headless UI + host test.
// Feeds music-like audio with a ringing resonance through the real processor, lets the editor's
// heat map run, presses FIND HOT SPOTS, renders the editor to PNG, and round-trips the state.
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "PluginEditor.h"

static int fails = 0;
static void check (bool ok, const juce::String& what) { std::printf ("%s %s\n", ok ? "ok:  " : "FAIL:", what.toRawUTF8()); if (! ok) ++fails; }

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    const juce::File outDir (argc > 1 ? juce::File::getCurrentWorkingDirectory().getChildFile (argv[1]) : juce::File::getCurrentWorkingDirectory());

    EpsilonSubtractiveProcessor proc;
    proc.setPlayConfigDetails (2, 2, 48000.0, 512);
    proc.prepareToPlay (48000.0, 512);

    std::unique_ptr<juce::AudioProcessorEditor> ed (proc.createEditor());
    auto* editor = dynamic_cast<EpsilonSubtractiveEditor*> (ed.get());
    check (editor != nullptr, "editor created");

    // Pink-ish noise + kick + a ringing 3.1 kHz resonance + a boxy 480 Hz bump
    juce::Random rng (11);
    juce::AudioBuffer<float> buf (2, 512); juce::MidiBuffer midi;
    double ph1 = 0, ph2 = 0, phk = 0; float b0 = 0, b1 = 0, b2 = 0; int t = 0;
    auto render = [&] {
        for (int i = 0; i < 512; ++i, ++t)
        {
            const float w = rng.nextFloat() * 2 - 1;
            b0 = 0.99765f * b0 + w * 0.0990460f; b1 = 0.96300f * b1 + w * 0.2965164f; b2 = 0.57000f * b2 + w * 1.0526913f;
            const float pink = (b0 + b1 + b2 + w * 0.1848f) * 0.05f;
            const float env = std::exp (-(float) (t % 24000) / 3000.0f);
            phk += 2 * juce::MathConstants<double>::pi * (50 + 80 * env) / 48000.0;
            ph1 += 2 * juce::MathConstants<double>::pi * 3150 / 48000.0;
            ph2 += 2 * juce::MathConstants<double>::pi * 480 / 48000.0;
            const float s = pink + 0.5f * env * (float) std::sin (phk) + 0.05f * (float) std::sin (ph1) + 0.04f * (float) std::sin (ph2);
            buf.setSample (0, i, s); buf.setSample (1, i, s);
        }
        proc.processBlock (buf, midi);
    };

    // run ~3 s of audio while pumping the message loop so the heat map's timer fires
    for (int frame = 0; frame < 90; ++frame)
    {
        for (int k = 0; k < 3; ++k) render();
        juce::MessageManager::getInstance()->runDispatchLoopUntil (33);
    }

    auto snap = [&] (const juce::String& name) {
        auto img = editor->createComponentSnapshot (editor->getLocalBounds(), true, 1.0f);
        juce::FileOutputStream os (outDir.getChildFile (name));
        os.setPosition (0); os.truncate();
        juce::PNGImageFormat().writeImageToStream (img, os);
        check (img.getWidth() == EpsilonSubtractiveEditor::kW, "snapshot " + name);
    };
    snap ("snapshot_before.png");

    // press FIND HOT SPOTS
    juce::TextButton* find = nullptr;
    std::function<void (juce::Component&)> walk = [&] (juce::Component& c) {
        for (auto* ch : c.getChildren()) { if (auto* b = dynamic_cast<juce::TextButton*> (ch)) if (b->getButtonText() == "FIND HOT SPOTS") find = b; walk (*ch); }
    };
    walk (*editor);
    check (find != nullptr, "FIND HOT SPOTS button exists");
    if (find) find->triggerClick();
    juce::MessageManager::getInstance()->runDispatchLoopUntil (50);

    const auto p = proc.readParams();
    bool harshCut = false, boxyCut = false;
    for (auto& b : p.band)
    {
        if (b.cutDb < -1 && std::abs (b.freq - 3150) < 300) harshCut = true;
        if (b.cutDb < -1 && std::abs (b.freq - 480) < 60) boxyCut = true;
        std::printf ("      band: %.0f Hz  %.1f dB  Q %.1f  (%s)\n", b.freq, b.cutDb, b.q, subtractive::zoneFor (b.freq).name);
    }
    check (harshCut, "FIND HOT SPOTS cut the 3.15 kHz ring (HARSH)");
    check (boxyCut, "FIND HOT SPOTS cut the 480 Hz bump (BOXY)");

    // make the HARSH band dynamic so the snapshot shows it riding
    for (int b = 0; b < subtractive::kNumBands; ++b)
        if (std::abs (p.band[b].freq - 3150) < 300)
        {
            auto* d = proc.apvts.getParameter (EpsilonSubtractiveProcessor::bandId (b, "dyn"));  d->setValueNotifyingHost (1.0f);
            auto* t = proc.apvts.getParameter (EpsilonSubtractiveProcessor::bandId (b, "thr"));  t->setValueNotifyingHost (t->convertTo0to1 (-42.0f));
        }
    for (int frame = 0; frame < 45; ++frame) { for (int k = 0; k < 3; ++k) render(); juce::MessageManager::getInstance()->runDispatchLoopUntil (33); }
    snap ("snapshot_after.png");
    float live[subtractive::kNumBands]; proc.liveCuts (live);
    bool riding = false; for (int b = 0; b < subtractive::kNumBands; ++b) riding |= (live[b] < -0.5f && live[b] > -8.9f) || live[b] < -0.5f;
    check (riding, "dynamic band is cutting live");

    // LISTEN on band 3 (BOXY)
    auto* lp = proc.apvts.getParameter ("listen"); lp->setValueNotifyingHost (lp->convertTo0to1 (3.0f));
    for (int frame = 0; frame < 20; ++frame) { for (int k = 0; k < 3; ++k) render(); juce::MessageManager::getInstance()->runDispatchLoopUntil (33); }
    snap ("snapshot_listen.png");
    lp->setValueNotifyingHost (0.0f);

    // HELP panel
    juce::TextButton* helpB = nullptr;
    std::function<void (juce::Component&)> walk2 = [&] (juce::Component& c) {
        for (auto* ch : c.getChildren()) { if (auto* b = dynamic_cast<juce::TextButton*> (ch)) if (b->getButtonText() == "?") helpB = b; walk2 (*ch); }
    };
    walk2 (*editor);
    check (helpB != nullptr, "HELP button exists");
    if (helpB) helpB->triggerClick();
    juce::MessageManager::getInstance()->runDispatchLoopUntil (50);
    snap ("snapshot_help.png");
    if (helpB) helpB->triggerClick();

    // GUI cost: time 60 full repaints of the editor
    {
        juce::Image img (juce::Image::RGB, editor->getWidth(), editor->getHeight(), true);
        const auto t0 = juce::Time::getMillisecondCounterHiRes();
        for (int i = 0; i < 60; ++i) { juce::Graphics g (img); editor->paintEntireComponent (g, true); }
        const double ms = (juce::Time::getMillisecondCounterHiRes() - t0) / 60.0;
        std::printf ("      full-window repaint: %.2f ms per frame\n", ms);
        check (ms < 80.0, "full-window repaint (only on open / resize) under 80 ms");
        // what actually happens 30x a second while playing: only the heat display repaints
        juce::Component* disp = nullptr;
        std::function<void (juce::Component&)> find = [&] (juce::Component& c) { for (auto* ch : c.getChildren()) { if (dynamic_cast<HeatDisplay*> (ch)) disp = ch; find (*ch); } };
        find (*editor);
        if (disp)
        {
            juce::Image di (juce::Image::RGB, disp->getWidth(), disp->getHeight(), true);
            const auto t1 = juce::Time::getMillisecondCounterHiRes();
            for (int i = 0; i < 60; ++i) { juce::Graphics g (di); disp->paintEntireComponent (g, true); }
            const double dms = (juce::Time::getMillisecondCounterHiRes() - t1) / 60.0;
            std::printf ("      heat display frame:  %.2f ms (budget 33 ms at 30 fps)\n", dms);
            check (dms < 16.0, "heat display frame under half the 30 fps budget");
        }
    }

    // State round trip
    juce::MemoryBlock state; proc.getStateInformation (state);
    EpsilonSubtractiveProcessor other; other.setStateInformation (state.getData(), (int) state.getSize());
    const auto q = other.readParams();
    bool same = true;
    for (int b = 0; b < subtractive::kNumBands; ++b) same &= std::abs (q.band[b].cutDb - p.band[b].cutDb) < 0.01f && std::abs (q.band[b].freq - p.band[b].freq) < 0.5f;
    check (same, "session save / reload restores every band");

    ed.reset();
    std::printf (fails ? "\n%d UI FAILURE(S)\n" : "\nALL UI TESTS PASSED\n", fails);
    return fails ? 1 : 0;
}
