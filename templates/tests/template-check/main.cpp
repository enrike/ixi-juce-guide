#include <JuceHeader.h>
#include "look/IxiUiKit.h"
#include "session/SessionStore.h"
#include "session/SessionRow.h"
#include "snippets/TimedMessageLock.h"
#include "standalone/MaximiseButton.h"
#include "standalone/FullScreen.h"
#include "ui/RegionEditor.h"
#include <iostream>
static int fails = 0;
static void check (bool ok, const char* what) { std::cout << (ok ? "  [ok]   " : "  [FAIL] ") << what << std::endl; if (! ok) ++fails; }
int main (int, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    const juce::File out (argv[1]); out.createDirectory();
    ixi::SessionStore store ("Slicer");
    store.looksValid = [] (const juce::var& v) { return v["boxes"].isArray(); };
    auto mk = [] (const char* app) { auto* o = new juce::DynamicObject(); o->setProperty ("app", app); o->setProperty ("boxes", juce::Array<juce::var>()); return juce::var (o); };
    check (store.isSessionObject (mk ("Slicer")), "own session accepted");
    check (! store.isSessionObject (mk ("Lauki")), "other app's session refused");
    check (store.suggestedFileName ("My Drums!.wav").startsWith ("slicer-my_drums_-"), "suggested file name");
    store.sessions["a.json"] = { out.getChildFile ("a.json"), mk ("Slicer") };
    store.sessions["b.json"] = { out.getChildFile ("b.json"), mk ("Slicer") };
    store.selected = "b.json";
    juce::ValueTree st ("State"); store.toState (st);
    ixi::SessionStore back ("Slicer"); back.looksValid = store.looksValid; back.fromState (st);
    check (back.sessions.size() == 2 && back.selectedIndex() == 1, "list + selection survive the plugin state");
    bool applied = false; back.apply = [&] (const juce::var&, const juce::File&) { applied = true; return true; };
    check (back.select (0).contains ("\"a\" loaded") && applied && back.selected == "a.json", "select applies and reports");
    check (back.remove (0).contains ("file is kept") && back.sessions.size() == 1 && back.selected.isEmpty(), "remove keeps the file, clears selection");
    // samples: absolute path, by name next to the session, missing
    auto wav = out.getChildFile ("s1.wav"); wav.replaceWithText ("x");
    auto* sess = new juce::DynamicObject(); juce::Array<juce::var> smp;
    auto e1 = ixi::SessionStore::sampleEntry (juce::File ("/nowhere/s1.wav")); smp.add (e1);
    auto* e2 = new juce::DynamicObject(); e2->setProperty ("path", "/nowhere/gone.wav"); smp.add (juce::var (e2));
    sess->setProperty ("samples", smp); sess->setProperty ("activeSample", 0);
    juce::StringArray missing; int active = -1;
    auto files = ixi::SessionStore::resolveSamples (juce::var (sess), out.getChildFile ("a.json"), missing, active);
    check (files.size() == 1 && files[0] == wav && active == 0, "sample found by name next to the session");
    check (missing.size() == 1 && missing[0] == "gone.wav", "missing sample reported");
    // UI snapshot
    ixi::ui::IxiLookAndFeel lnf; juce::LookAndFeel::setDefaultLookAndFeel (&lnf);
    ixi::SessionRow row ("Slicer");
    row.setSessions ({ "slicer-drums-2026", "b" }, 0);
    juce::Component card; card.setSize (290, ixi::SessionRow::idealHeight + 40);
    struct Card : juce::Component { void paint (juce::Graphics& g) override { g.fillAll (ixi::ui::panel); ixi::ui::paintCard (g, getLocalBounds().reduced (4)); } } bg;
    bg.setBounds (card.getLocalBounds()); card.addAndMakeVisible (bg);
    ixi::ui::Heading h ("Settings"); h.setBounds (14, 10, 200, 16); card.addAndMakeVisible (h);
    row.setBounds (14, 30, 262, ixi::SessionRow::idealHeight); card.addAndMakeVisible (row);
    auto img = card.createComponentSnapshot (card.getLocalBounds(), true, 2.0f);
    juce::FileOutputStream fos (out.getChildFile ("session_row.png")); fos.setPosition (0); fos.truncate();
    juce::PNGImageFormat().writeImageToStream (img, fos);
    int selected = -1; row.onSelect = [&] (int i) { selected = i; };
    row.combo.itemChosen (1); check (selected == 0, "picking the current session again fires onSelect");
    // timed lock: from another thread while the message thread is blocked -> gives up
    bool gaveUp = false;
    std::thread t ([&] { auto l = ixi::TimedMessageLock::ifNeeded (100); gaveUp = l != nullptr && ! l->isLocked(); });
    t.join();   // the message thread is busy here (joining), so the lock cannot be had
    check (gaveUp, "TimedMessageLock gives up when the message thread is blocked");
    ixi::MaximiseButton mb; juce::ignoreUnused (mb);
    // full screen: the window fills the display and gets its bounds back
    {
        juce::DocumentWindow w ("Full", juce::Colours::black, juce::DocumentWindow::allButtons);
        w.setBounds (100, 80, 500, 400); w.setVisible (true);
        const auto normal = w.getBounds(), display = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay()->logicalBounds.getSmallestIntegerContainer();
        ixi::setWindowFullScreen (w, true);  check (w.isKioskMode() && w.getBounds() == display, "full screen fills the display");
        ixi::setWindowFullScreen (w, false); check (! w.isKioskMode() && w.getBounds() == normal, "leaving it restores the bounds");
        ixi::setWindowFullScreen (w, true); ixi::leaveFullScreen (w); check (w.getBounds() == normal, "closing in full screen restores them too");
    }
    // Region (Start / End) as Lauki: values, Full / double-click with gestures, labels
    {
        ixi::ui::RegionSection rs; rs.setBounds (0, 0, 262, ixi::ui::RegionSection::kHeight);
        float s0 = -1, e0 = -1; int gestures = 0, resets = 0;
        rs.editor.onChange = [&] (float s, float e) { s0 = s; e0 = e; };
        rs.editor.onGestureStart = [&] { ++gestures; };
        rs.editor.onGestureEnd = [&] { --gestures; };
        rs.editor.onReset = [&] { ++resets; };
        rs.editor.setPeaks (1, std::vector<float> (512, 0.5f));
        rs.setValues (0.25f, 0.75f, 4.0);
        check (juce::approximatelyEqual (rs.editor.start(), 0.25f) && juce::approximatelyEqual (rs.editor.end(), 0.75f), "RegionSection shows the values");
        rs.editor.reset();
        check (juce::approximatelyEqual (s0, 0.0f) && juce::approximatelyEqual (e0, 1.0f) && gestures == 0 && resets == 1, "Full: 0..1, one closed gesture, onReset");
        rs.setValues (0.25f, 0.75f, 4.0);
        juce::ignoreUnused (rs.createComponentSnapshot (rs.getLocalBounds()));
        ixi::ui::LogoLink logo (juce::Image (juce::Image::ARGB, 44, 28, true));
        check (logo.idealWidth() == 31, "LogoLink keeps the logo's proportions at 20 px");
    }
    // item cards (guide §3): the switch with mixed values, the delete button that only asks for all, the ALL badge
    {
        ixi::ui::SegmentedToggle seg ("OFF", "ON", ixi::ui::amber);
        seg.setState (true); seg.setMixed(); check (seg.isMixed(), "SegmentedToggle: mixed");
        seg.setState (true); check (! seg.isMixed() && seg.getState(), "SegmentedToggle: the same state again ends mixed");
        ixi::ui::Badge badge; badge.set ("ALL PADS", ixi::ui::Badge::Tone::neutral); const int small = badge.getIdealWidth();
        badge.set ("ALL PADS", ixi::ui::Badge::Tone::all); check (badge.getIdealWidth() > small, "Badge: ALL is a little bigger");
        ixi::ui::ConfirmButton plain ("delete all", ixi::ui::StyledButton::danger(), 10.0f), del ("Delete", ixi::ui::StyledButton::danger(), 11.0f);
        int plainRuns = 0, runs = 0; bool all = false;
        plain.onConfirm = [&] { ++plainRuns; }; del.onConfirm = [&] { ++runs; };
        plain.onClick(); check (plain.isArmed() && plainRuns == 0, "ConfirmButton: asks");
        plain.onClick(); check (! plain.isArmed() && plainRuns == 1, "ConfirmButton: the second click confirms");
        del.asks = [&] { return all; }; del.minGapMs = 600;
        del.onClick(); check (runs == 1 && ! del.isArmed(), "asks false: at once");
        all = true;
        del.onClick(); check (runs == 1 && ! del.isArmed(), "asks true, too soon: nothing");
        juce::Thread::sleep (650); del.onClick(); check (runs == 1 && del.isArmed(), "asks true: Sure?");
        del.onClick(); check (runs == 1, "a double click does not confirm");
        juce::Thread::sleep (650); del.onClick(); check (runs == 2 && ! del.isArmed(), "a slower second click confirms");
    }
    juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
    std::cout << (fails == 0 ? "ALL TEMPLATE CHECKS PASSED" : "FAILED") << std::endl;
    return fails;
}
