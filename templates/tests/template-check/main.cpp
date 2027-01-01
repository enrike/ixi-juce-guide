#include <JuceHeader.h>
#include <BinaryData.h>
#include "look/IxiUiKit.h"
#include "look/BackImage.h"
#include "session/SessionStore.h"
#include "session/SessionRow.h"
#include "snippets/PitchGrid.h"
#include "source/CleanReader.h"
#include "source/Limiter.h"
#include "source/LoopEnds.h"
#include "snippets/TimedMessageLock.h"
#include "standalone/MaximiseButton.h"
#include "standalone/FullScreen.h"
#include "ui/CardStack.h"
#include "ui/RegionEditor.h"
#include "ui/Toast.h"
#include <iostream>
#if JUCE_LINUX
 #include <csignal>
 #include <sys/resource.h>
#endif
static int fails = 0;
static void check (bool ok, const char* what) { std::cout << (ok ? "  [ok]   " : "  [FAIL] ") << what << std::endl; if (! ok) ++fails; }

/** A wav with a falling tone; `peak` over 1 only for float. */
static void makeWav (const juce::File& f, int bits, bool floating, int channels, int length, float peak, double rate = 44100.0)
{
    f.getParentDirectory().createDirectory(); f.deleteFile();
    std::unique_ptr<juce::OutputStream> stream = f.createOutputStream();
    auto w = juce::WavAudioFormat().createWriterFor (stream, juce::AudioFormatWriterOptions().withSampleRate (rate).withNumChannels (channels).withBitsPerSample (bits)
                 .withSampleFormat (floating ? juce::AudioFormatWriterOptions::SampleFormat::floatingPoint : juce::AudioFormatWriterOptions::SampleFormat::integral));
    juce::AudioBuffer<float> b (channels, length);
    for (int c = 0; c < channels; ++c)
        for (int i = 0; i < length; ++i) b.setSample (c, i, peak * std::cos ((float) i * (0.05f + 0.01f * (float) c)) * (1.0f - 0.5f * (float) i / (float) length));
    w->writeFromAudioSampleBuffer (b, 0, length);
}
/** The biggest difference between two sounds; 99 when they are not of the same size. */
static float difference (const juce::File& a, const juce::File& b)
{
    juce::AudioFormatManager m; m.registerBasicFormats();
    const std::unique_ptr<juce::AudioFormatReader> x (m.createReaderFor (a)), y (m.createReaderFor (b));
    if (x == nullptr || y == nullptr || x->lengthInSamples != y->lengthInSamples || x->numChannels != y->numChannels || ! juce::exactlyEqual (x->sampleRate, y->sampleRate)) return 99.0f;
    const int n = (int) x->lengthInSamples, ch = (int) x->numChannels;
    juce::AudioBuffer<float> p (ch, n), q (ch, n);
    x->read (&p, 0, n, 0, true, true); y->read (&q, 0, n, 0, true, true);
    float worst = 0;
    for (int c = 0; c < ch; ++c) for (int i = 0; i < n; ++i) worst = std::max (worst, std::abs (p.getSample (c, i) - q.getSample (c, i)));
    return worst;
}
static void sessionInOneFile (const juce::File& dir)
{
    using P = ixi::SessionPackage;
    dir.deleteRecursively(); dir.createDirectory();
    const auto sounds = dir.getChildFile ("my sounds"), other = dir.getChildFile ("other");
    const auto k16 = sounds.getChildFile ("kick.wav"), k24 = other.getChildFile ("Kick.wav"), f32 = sounds.getChildFile (juce::String::fromUTF8 ("\xc3\xb1" "and\xc3\xba.wav")),
               hot = sounds.getChildFile ("hot.wav"), mp3 = sounds.getChildFile ("song.mp3"), picture = sounds.getChildFile ("score.png");
    makeWav (k16, 16, false, 2, 30000, 0.9f); makeWav (k24, 24, false, 1, 70001, 0.5f, 48000.0); makeWav (f32, 32, true, 2, 66000, 1.0f); makeWav (hot, 32, true, 2, 9000, 2.5f);
    mp3.replaceWithText ("not really one"); picture.replaceWithText ("a picture");
    const auto link = [] (const juce::File& f, const char* name = nullptr) { auto v = ixi::SessionStore::sampleEntry (f); if (name != nullptr) v.getDynamicObject()->setProperty ("name", name); return v; };
    const auto session = [&] (const char* app)
    {
        auto* o = new juce::DynamicObject();
        o->setProperty ("app", app);
        o->setProperty ("samples", juce::Array<juce::var> { link (k16, "My kick.wav"), link (k24), link (f32), link (hot), link (mp3), link (k16), link (dir.getChildFile ("gone.wav")),
                                                           juce::JSON::parse (R"({ "path": "builtin:plasma", "name": "plasma" })") });
        o->setProperty ("image", link (picture));
        o->setProperty ("item", juce::JSON::parse (R"({ "path": [[0, 1], [2, 3]], "inside": { "buffer": null } })"));   // SHELL's movements are a "path" too
        o->getProperty ("item")["inside"].getDynamicObject()->setProperty ("buffer", link (f32));
        return juce::var (o);
    };
    const auto before = session ("Slicer");
    const auto json = juce::JSON::toString (before);
    const auto file = dir.getChildFile ("night.ixisession"), where = dir.getChildFile ("unpacked");
    const auto w = P::write (json, file);
    check (w.error.isEmpty() && w.files == 6 && w.bytes == file.getSize() && w.missing == juce::StringArray { "gone.wav" }, "one file: each sound goes in once, and what is missing is said");
    check (juce::JSON::toString (before) == json, "one file: the app's own session is not touched");
    {
        juce::ZipFile zip (file);
        juce::StringArray names; for (int i = 0; i < zip.getNumEntries(); ++i) names.add (zip.getEntry (i)->filename);
        check (names == juce::StringArray { "sounds/kick.flac", "sounds/Kick 2.flac", juce::String::fromUTF8 ("sounds/\xc3\xb1" "and\xc3\xba.flac"), "sounds/hot.wav", "sounds/song.mp3", "images/score.png", "session.json" },
               "one file: FLAC where it loses nothing, the rest as it is; the same name twice, and accents");
        const std::unique_ptr<juce::InputStream> in (zip.createStreamForEntry (*zip.getEntry ("session.json")));
        check (! in->readEntireStreamAsString().replace ("\\/", "/").contains (sounds.getFullPathName()), "one file: no folders of this computer, for what is inside");
    }
    juce::String error;
    sounds.moveFileTo (dir.getChildFile ("elsewhere")); other.moveFileTo (dir.getChildFile ("elsewhere 2"));
    const auto el = dir.getChildFile ("elsewhere"), el2 = dir.getChildFile ("elsewhere 2");
    const auto v = P::unpack (file, where, error);
    const auto at = [&v] (int i) { return juce::File (v["samples"][i]["path"].toString()); };
    check (error.isEmpty() && ! v.hasProperty ("package") && v["samples"][0]["name"] == "My kick.wav" && at (0) == at (5) && at (0) != at (1) && v["samples"][7]["path"] == "builtin:plasma"
               && v["item"]["path"][1][1].toString() == "3" && juce::File (v["item"]["inside"]["buffer"]["path"].toString()) == at (2), "one file: opened, the same session with its names");
    check (juce::exactlyEqual (difference (at (0), el.getChildFile ("kick.wav")), 0.0f) && juce::exactlyEqual (difference (at (1), el2.getChildFile ("Kick.wav")), 0.0f), "one file: 16 and 24 bits come back exact");
    const auto fl = difference (at (2), el.getChildFile (f32.getFileName()));
    check (fl > 0 && fl < 2.5e-7f, "one file: floating point comes back in 24 bits");
    check (at (3).hasIdenticalContentTo (el.getChildFile ("hot.wav")) && at (4).hasIdenticalContentTo (el.getChildFile ("song.mp3")) && juce::File (v["image"]["path"].toString()).hasIdenticalContentTo (el.getChildFile ("score.png")),
           "one file: over 0 dBFS, compressed sounds and the image, byte by byte");
    // again: nothing is written; a sound that is gone comes back
    const auto stamp = juce::Time (2020, 1, 1, 0, 0); at (0).setLastModificationTime (stamp); at (1).deleteFile();
    P::unpack (file, where, error);
    check (at (0).getLastModificationTime() == stamp && at (1).existsAsFile() && where.getNumberOfChildFiles (juce::File::findDirectories) == 1, "one file: opened again, only what is not there is written");
    // the same name with other sounds does not touch the first ones
    const auto second = dir.getChildFile ("b").getChildFile ("night.ixisession"); second.getParentDirectory().createDirectory();
    auto* small = new juce::DynamicObject(); small->setProperty ("app", "Slicer"); small->setProperty ("samples", juce::Array<juce::var> { link (el.getChildFile ("hot.wav")) });
    P::write (juce::JSON::toString (juce::var (small)), second);
    P::unpack (second, where, error);
    check (error.isEmpty() && where.getNumberOfChildFiles (juce::File::findDirectories) == 2 && juce::exactlyEqual (difference (at (0), el.getChildFile ("kick.wav")), 0.0f), "one file: another with the same name has its own folder");

    // damaged or malicious files: no crash, and nothing written outside
    const auto bad = dir.getChildFile ("bad.ixisession"), fresh = dir.getChildFile ("fresh");
    juce::MemoryBlock whole; file.loadFileAsData (whole);
    juce::Random random (7);
    bool calm = true;
    for (int k = 0; k < 300; ++k)
    {
        auto part = whole;
        if (k % 2 == 0) part.setSize ((size_t) random.nextInt ((int) whole.getSize()));
        else for (int n = 0; n < 40; ++n) part[whole.getSize() - 1 - (size_t) random.nextInt (1200)] = (char) random.nextInt (256);
        bad.replaceWithData (part.getData(), part.getSize());
        const auto got = P::unpack (bad, fresh, error);
        calm = calm && (got.isObject() || error.isNotEmpty());
    }
    check (calm, "one file: cut or damaged, it says so");
    fresh.deleteRecursively();
    const auto make = [&bad] (const juce::String& inside, const juce::String& text)
    {
        juce::ZipFile::Builder b;
        b.addEntry (std::make_unique<juce::MemoryInputStream> (text.toRawUTF8(), text.getNumBytesAsUTF8(), true), 9, "session.json", {});
        b.addEntry (std::make_unique<juce::MemoryInputStream> ("evil", 4, true), 0, inside, {});
        bad.deleteFile(); juce::FileOutputStream o (bad); b.writeToStream (o, nullptr);
    };
    make ("../../evil.wav", R"({ "app": "Slicer", "samples": [{ "path": "../../evil.wav", "name": "x" }] })");
    const auto evil = P::unpack (bad, fresh, error);
    check (juce::File (evil["samples"][0]["path"].toString()).isAChildOf (fresh) && ! dir.getChildFile ("evil.wav").exists() && ! dir.getSiblingFile ("evil.wav").exists(), "one file: nothing is written outside its folder");
    make ("sounds/run.sh", R"({ "app": "Slicer", "samples": [{ "path": "sounds/run.sh", "name": "x" }] })");
    P::unpack (bad, fresh, error);
    check (error.contains ("damaged") && fresh.findChildFiles (juce::File::findFiles, true, "*.sh").isEmpty(), "one file: only sounds and images come out");
    make ("sounds/a.wav", R"({ "app": "Slicer", "package": 2, "samples": [] })");
    check (P::unpack (bad, fresh, error).isVoid() && error.contains ("newer version"), "one file: a later format is refused, and says why");
    { std::atomic<bool> cancel { true }; const auto never = dir.getChildFile ("never.ixisession"); check (P::write (json, never, &cancel).error.isNotEmpty() && ! never.exists(), "one file: cancelled, nothing is left"); }
    {
        const auto kept = file.getSize();
        const auto blocked = dir.getChildFile ("no folder").getChildFile ("x.ixisession");
        check (P::write (json, blocked).error.contains ("Could not write") && file.getSize() == kept, "one file: where it cannot be written, it says so");
    }

    // through the store
    ixi::SessionStore store ("Slicer"); store.unpackedFolder = dir.getChildFile ("store");
    juce::var applied; store.apply = [&applied] (const juce::var& x, const juce::File&) { applied = x; return true; };
    int index = -1;
    const auto msg = store.importFiles ({ file, bad }, index);
    check (msg.startsWith ("Imported 1 session.") && msg.contains ("newer version") && store.messageIsError && index == 0 && store.displayNames()[0] == "night (sounds)", "store: import, with its name in the combo");
    store.select (0);
    const juce::File first (applied["samples"][0]["path"].toString());
    check (first.isAChildOf (store.unpackedFolder) && first.existsAsFile(), "store: applied with the files of its folder");
    juce::ValueTree state ("STATE"); store.toState (state);
    ixi::SessionStore later ("Slicer"); later.unpackedFolder = store.unpackedFolder; later.apply = store.apply; later.fromState (state);
    store.unpackedFolder.deleteRecursively(); applied = juce::var();
    later.select (0);
    check (later.selectedIndex() == 0 && juce::File (applied["samples"][0]["path"].toString()).existsAsFile(), "store: saved with the state; its sounds come back when their folder is deleted");
    {
        ixi::SessionStore lauki ("Lauki"); lauki.unpackedFolder = dir.getChildFile ("lauki");
        check (lauki.importFiles ({ file }, index).contains ("Not Lauki sessions: night.ixisession") && ! lauki.unpackedFolder.exists(), "store: another app's is refused and writes nothing");
    }
    {
        const auto byHand = dir.getChildFile ("by hand"); juce::ZipFile (file).uncompressTo (byHand);
        juce::StringArray missing; int active = -1;
        const auto found = ixi::SessionStore::resolveSamples (juce::JSON::parse (byHand.getChildFile ("session.json")), byHand.getChildFile ("session.json"), missing, active);
        check (found.size() == 6 && found[0] == byHand.getChildFile ("sounds/kick.flac"), "store: unpacked by hand, session.json finds its sounds");
    }
    const auto wait = [] (const std::function<bool()>& until) { const auto end = juce::Time::getMillisecondCounter() + 15000; while (! until() && juce::Time::getMillisecondCounter() < end) juce::MessageManager::getInstance()->runDispatchLoopUntil (5); return until(); };
    juce::StringArray said;
    auto live = session ("Slicer"); live.getDynamicObject()->setProperty ("samples", juce::Array<juce::var> { link (el.getChildFile ("kick.wav")) }); live.getDynamicObject()->removeProperty ("image"); live.getDynamicObject()->removeProperty ("item");
    store.snapshot = [&live] { return live; };
    store.saveWithSounds (dir.getChildFile ("mine.ixisession"), [&said] (const juce::String& m) { said.add (m); });
    const bool busy = store.isSaving();
    store.saveWithSounds (dir.getChildFile ("mine 2.ixisession"), [&said] (const juce::String& m) { said.add (m); });
    const bool ended = wait ([&store] { return ! store.isSaving(); });
    check (busy && ended && said.size() == 3 && said[1].contains ("still being saved") && said[2].startsWith ("Saved \"mine.ixisession\", ") && ! store.messageIsError && store.selected == "mine.ixisession"
               && dir.getChildFile ("mine.ixisession").existsAsFile() && ! dir.getChildFile ("mine 2.ixisession").exists(), "store: saved on its own thread, one at a time, and it becomes the current one");
    for (int k = 0; k < 20; ++k)
    {
        auto gone = std::make_unique<ixi::SessionStore> ("Slicer"); gone->snapshot = [&] { return session ("Slicer"); };
        gone->saveWithSounds (dir.getChildFile ("closing.ixisession"), [] (const juce::String&) {});
        juce::Thread::sleep (k % 5); gone.reset();   // the app closes while it is being saved
    }
    juce::MessageManager::getInstance()->runDispatchLoopUntil (50);
    check (juce::File::getSpecialLocation (juce::File::tempDirectory).findChildFiles (juce::File::findDirectories, false, "ixi-session-*").isEmpty(), "store: closing while it saves is safe and leaves nothing behind");
}

static void savingFaults (const juce::File& dir)
{
    dir.deleteRecursively(); dir.createDirectory();
    ixi::SessionStore store ("Slicer");
    int number = 0;
    store.snapshot = [&number] { auto* o = new juce::DynamicObject(); o->setProperty ("app", "Slicer"); o->setProperty ("n", ++number); o->setProperty ("text", juce::String::repeatedString ("x", 50000)); return juce::var (o); };
    const auto n = [&dir] (const char* name) { return (int) juce::JSON::parse (dir.getChildFile (name))["n"]; };
    store.saveTo (dir.getChildFile ("live 1.2")); store.saveTo (dir.getChildFile ("live 1.3")); store.saveTo (dir.getChildFile ("night.json"));
    check (n ("live 1.2.json") == 1 && n ("live 1.3.json") == 2 && n ("night.json") == 3 && store.sessions.size() == 3 && store.selected == "night.json", "save: names with a dot do not write over each other");
    const auto named = [&dir] (const char* from) { return ixi::SessionStore::withExtension (dir.getChildFile (from), "ixisession").getFileName(); };
    check (named ("live 1.2") == "live 1.2.ixisession" && named ("a.json") == "a.ixisession" && named ("a.ixisession") == "a.ixisession", "save with sounds: the same names");
   #if JUCE_LINUX
    // as with the disk full: a file cannot go over 20000 bytes
    const auto sound = dir.getChildFile ("noise.wav"); makeWav (sound, 16, false, 2, 30000, 0.9f);
    const auto package = dir.getChildFile ("all.ixisession");
    auto* o = new juce::DynamicObject(); o->setProperty ("samples", juce::Array<juce::var> { ixi::SessionStore::sampleEntry (sound) });
    const auto json = juce::JSON::toString (juce::var (o));
    ixi::SessionPackage::write (json, package);
    const auto good = package.getSize();
    rlimit before {}; getrlimit (RLIMIT_FSIZE, &before);
    const auto old = std::signal (SIGXFSZ, SIG_IGN);
    auto few = before; few.rlim_cur = 20000; setrlimit (RLIMIT_FSIZE, &few);
    const auto said = store.saveTo (dir.getChildFile ("night.json"));
    const bool red = store.messageIsError;
    const auto w = ixi::SessionPackage::write (json, package);
    setrlimit (RLIMIT_FSIZE, &before); std::signal (SIGXFSZ, old);
    check (red && said.contains ("Could not write") && n ("night.json") == 3, "save: with the disk full it says so, and the good session stays");
    check (w.error.contains ("Could not write") && good > 20000 && package.getSize() == good, "save with sounds: with the disk full, the same");
    check (dir.getNumberOfChildFiles (juce::File::findFiles) == 5, "save: nothing is left behind");
   #endif
}

int main (int, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    const juce::File out (argv[1]); out.createDirectory();
    ixi::SessionStore store ("Slicer");
    store.looksValid = [] (const juce::var& v) { return v["boxes"].isArray(); };
    auto mk = [] (const char* app) { auto* o = new juce::DynamicObject(); o->setProperty ("app", app); o->setProperty ("boxes", juce::Array<juce::var>()); return juce::var (o); };
    check (store.isSessionObject (mk ("Slicer")), "own session accepted");
    check (! store.isSessionObject (mk ("Lauki")), "other app's session refused");
    {
        ixi::SessionStore renamed ("Clinamen"); renamed.apply = [] (const juce::var&, const juce::File&) { return true; };
        const auto old = out.getChildFile ("old-name.json"); old.replaceWithText (juce::JSON::toString (mk ("Circles")));
        int at = -1;
        renamed.importFiles ({ old }, at);
        check (renamed.messageIsError, "an older name of the app: refused if the app does not say it");
        renamed.olderNames = { "Circles" };
        renamed.importFiles ({ old }, at);
        check (! renamed.messageIsError && at == 0, "an older name of the app: its sessions open");
        check (renamed.isSessionObject (mk ("clinamen")) && ! renamed.isSessionObject (mk ("Lauki")), "an older name: the present one too, the others not");
    }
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
    // its messages say whether they are errors (red toast), and files dropped on the window join the list
    {
        ixi::SessionStore m ("Slicer"); m.looksValid = store.looksValid; bool works = true;
        m.apply = [&] (const juce::var&, const juce::File&) { return works; };
        const auto good = out.getChildFile ("night.json"), other = out.getChildFile ("other.json");
        good.replaceWithText (juce::JSON::toString (mk ("Slicer"))); other.replaceWithText (juce::JSON::toString (mk ("Lauki")));
        int index = 5;
        check (m.importFiles ({ good }, index) == "Imported 1 session." && index == 0 && ! m.messageIsError, "import: a normal message");
        check (m.importFiles ({ other, good }, index).endsWith ("Not Slicer sessions: other.json.") && index == 0 && m.messageIsError, "import: another app's file is an error");
        check (m.select (0).contains ("loaded") && ! m.messageIsError, "select: a normal message");
        check (m.select (0, { "kick.wav" }).contains ("Missing: kick.wav") && m.messageIsError, "select: a missing sample is an error");
        works = false; check (m.select (0).startsWith ("Could not") && m.messageIsError, "select: could not apply is an error");
        check (m.remove (0).isNotEmpty() && ! m.messageIsError, "remove: a normal message");
        good.deleteFile(); other.deleteFile();
    }
    // presets: in the list at once and in older states, not written to the state, removed ones stay removed
    {
        const auto isMine = store.looksValid;
        auto addTwo = [&] (ixi::SessionStore& s)
        {
            s.looksValid = isMine;
            const juce::String one (R"({"app":"Slicer","boxes":[],"v":1})"), two (R"({"app":"Slicer","boxes":[],"v":2})");
            return s.addPreset ("1 Calm.json", one.toRawUTF8(), (int) one.getNumBytesAsUTF8())
                && s.addPreset ("2 Rhythm.json", two.toRawUTF8(), (int) two.getNumBytesAsUTF8());
        };
        ixi::SessionStore p ("Slicer");
        check (addTwo (p) && p.displayNames() == juce::StringArray ({ "1 Calm", "2 Rhythm" }) && p.selected.isEmpty(), "presets in the list, none selected");
        p.fromState (st);
        check (p.sessions.size() == 4 && p.selected == "b.json" && p.keyAt (0) == "1 Calm.json", "a state from before the presets gets them, first in the list");
        int v = 0; juce::File from ("/x"); p.apply = [&] (const juce::var& d, const juce::File& f) { v = (int) d["v"]; from = f; return true; };
        check (p.select (1).contains ("\"2 Rhythm\" loaded") && v == 2 && from == juce::File(), "a preset applies, without a file");
        juce::ValueTree s1 ("State"); p.toState (s1);
        check (! s1["sessions"].toString().contains ("Rhythm"), "presets are not written to the state");
        ixi::SessionStore q ("Slicer"); addTwo (q); q.fromState (s1);
        check (q.sessions.size() == 4 && q.selected == "2 Rhythm.json", "a selected preset is still selected after reopening");
        check (! q.remove (q.selectedIndex()).contains ("file") && q.selected.isEmpty(), "a preset can be removed");
        juce::ValueTree s2 ("State"); q.toState (s2);
        ixi::SessionStore r ("Slicer"); addTwo (r); r.fromState (s2);
        check (r.sessions.size() == 3 && r.sessions.count ("2 Rhythm.json") == 0, "a removed preset stays removed after reopening");
        r.sessions["1 Calm.json"] = { out.getChildFile ("1 Calm.json"), mk ("Slicer") };
        juce::ValueTree s3 ("State"); r.toState (s3);
        ixi::SessionStore u ("Slicer"); addTwo (u); u.fromState (s3);
        check (! u.sessions["1 Calm.json"].preset && u.sessions["1 Calm.json"].file.getFileName() == "1 Calm.json", "the user's file with a preset's name wins");
        const auto idx = [] (ixi::SessionStore& where, const char* key) { int i = 0; for (auto& [k, e] : where.sessions) { if (k == key) return i; ++i; } return -1; };
        check (u.remove (idx (u, "1 Calm.json")).contains ("file is kept") && u.sessions["1 Calm.json"].preset, "x on the user's file with a preset's name: the preset comes back");
        check (u.remove (idx (u, "1 Calm.json")).startsWith ("Removed the preset") && u.sessions.count ("1 Calm.json") == 0, "and x on the preset takes it off");
        juce::ValueTree s4 ("STATE"); u.sessions["1 Calm.json"] = { out.getChildFile ("1 Calm.json"), mk ("Slicer") }; u.remove (idx (u, "1 Calm.json")); u.toState (s4);
        ixi::SessionStore w ("Slicer"); addTwo (w); w.fromState (s4);
        check (w.sessions.count ("1 Calm.json") == 0, "a preset removed before stays removed when the user's file goes");
        juce::File gone = out.getChildFile ("no such folder"), there = out;
        ixi::SessionStore::useFolderThatExists (gone); ixi::SessionStore::useFolderThatExists (there);
        check (gone == juce::File::getSpecialLocation (juce::File::userHomeDirectory) && there == out, "dialogs: a folder that is not there becomes the home folder");
       #if ! JUCE_DEBUG   // addPreset asserts on these
        const juce::String other (R"({"app":"Lauki","boxes":[]})"), withSamples (R"({"app":"Slicer","boxes":[],"samples":[]})");
        check (! r.addPreset ("x.json", other.toRawUTF8(), (int) other.getNumBytesAsUTF8())
                   && ! r.addPreset ("y.json", withSamples.toRawUTF8(), (int) withSamples.getNumBytesAsUTF8()), "refused: another app's preset, a preset with samples");
       #endif
        const char* original = BinaryData::getNamedResourceOriginalFilename ("_1_Calm_json");
        check (original != nullptr && juce::String (original) == "1 Calm.json" && BinaryData::_1_Calm_jsonSize > 0, "name of an embedded preset");
    }
    // scales: well formed, the first nine where they were (host parameter, sessions), snapping
    {
        bool wellFormed = true; juce::StringArray ids;
        for (const auto& s : ixi::kScales)
        {
            wellFormed = wellFormed && s.count > 0 && s.count <= 12 && juce::approximatelyEqual (s.steps[0], 0.0) && s.steps[s.count - 1] < 12;
            for (int k = 1; k < s.count; ++k) wellFormed = wellFormed && s.steps[k] > s.steps[k - 1];
            ids.add (s.id);
        }
        const int all = ids.size(); ids.removeDuplicates (false);
        check (wellFormed && all == 16 && ids.size() == all, "16 scales, ascending from the root, each with its id");
        check (ids.indexOf ("chromatic") == 0 && ids.indexOf ("minpenta") == ixi::kDefaultScale && ids.indexOf ("whole") == 8, "the older scales keep their index");
        // as before for the scales in whole semitones (reference: the former search, semitone by semitone)
        auto former = [] (double semis, const ixi::ScaleDef& sc, int lo, int hi)
        {
            auto in = [&] (int n) { for (int k = 0; k < sc.count; ++k) if (juce::roundToInt (sc.steps[k]) == ((n % 12) + 12) % 12) return true; return false; };
            const int r = std::clamp ((int) std::lround (semis), lo, hi);
            for (int k = 0; k <= hi - lo; ++k)
            {
                int best = 0; bool found = false;
                for (int c : { r + k, r - k })
                    if (c >= lo && c <= hi && in (c) && (! found || std::abs (c - semis) < std::abs (best - semis))) { best = c; found = true; }
                if (found) return (double) best;
            }
            return (double) r;
        };
        const int pelog = ids.indexOf ("pelog");
        int compared = 0, different = 0;
        for (int sc = 0; sc < ixi::kNumScales; ++sc)
            for (auto range : { juce::Range<int> (-12, 12), { -36, 36 }, { 1, 8 }, { -5, 3 }, { 1, 2 } })
                for (int i = -4007; sc != pelog && i <= 4007; i += 7)   // never on a tie
                {
                    const double semis = i / 100.0 + 0.001;
                    ++compared;
                    if (std::abs (former (semis, ixi::kScales[sc], range.getStart(), range.getEnd()) - ixi::snapToScale (semis, sc, range.getStart(), range.getEnd())) > 1e-9) ++different;
                }
        check (compared > 50000 && different == 0, "the scales in semitones snap as before");
        juce::Array<double> notes; int roots = 0;
        ixi::forEachScaleNote (pelog, -12, 12, [&] (double semis, bool root) { notes.add (semis); roots += root ? 1 : 0; });
        check (notes.size() == 11 && roots == 3 && std::abs (notes[1] + 10.8) < 1e-9 && std::abs (notes[9] - 7.85) < 1e-9, "the notes of Pelog, two octaves");
        check (std::abs (ixi::snapToScale (7.0, pelog, -12, 12) - 6.7) < 1e-9 && std::abs (ixi::snapToScale (-4.9, pelog, -12, 12) + 5.3) < 1e-9
                   && ixi::snapToScale (12.9, pelog, -12, 12) <= 12.0, "Pelog snaps to its own cents");
    }
    // samples: absolute path, by name next to the session, missing
    auto wav = out.getChildFile ("s1.wav"); wav.replaceWithText ("x");
    auto* sess = new juce::DynamicObject(); juce::Array<juce::var> smp;
    auto e1 = ixi::SessionStore::sampleEntry (juce::File ("/nowhere/s1.wav")); smp.add (e1);
    auto* e2 = new juce::DynamicObject(); e2->setProperty ("path", "/nowhere/gone.wav"); smp.add (juce::var (e2));
    sess->setProperty ("samples", smp); sess->setProperty ("activeSample", 0);
    juce::StringArray missing; int active = -1;
    auto files = ixi::SessionStore::resolveSamples (juce::var (sess), out.getChildFile ("a.json"), missing, active);
    {
        // the background image is linked in the same way
        const auto picture = out.getChildFile ("back.png");
        picture.replaceWithText ("x");
        juce::String name;
        const bool byPath = ixi::SessionStore::resolveFile (ixi::SessionStore::sampleEntry (picture), {}, name) == picture;
        const auto elsewhere = juce::JSON::parse (R"({ "path": "C:\\Pictures\\back.png" })");
        const bool bySide = ixi::SessionStore::resolveFile (elsewhere, out.getChildFile ("a.json"), name) == picture && name == "back.png";
        picture.deleteFile();
        const bool gone = ixi::SessionStore::resolveFile (elsewhere, out.getChildFile ("a.json"), name) == juce::File() && name == "back.png";
        check (byPath && bySide && gone, "a linked file: by path, next to the session, missing (its name is kept)");
    }
    check (files.size() == 1 && files[0] == wav && active == 0, "sample found by name next to the session");
    check (missing.size() == 1 && missing[0] == "gone.wav", "missing sample reported");
    sessionInOneFile (out.getChildFile ("package"));
    savingFaults (out.getChildFile ("faults"));
    // messages: errors in red, longer, and not covered at once by the next message
    {
        double now = 1000; juce::Component field; field.setSize (460, 120);
        ixi::Toast toast; field.addChildComponent (toast); toast.clock = [&now] { return now; };
        toast.relayout = [&] { toast.placeIn (field.getLocalBounds()); };
        auto colour = [&] { return toast.createComponentSnapshot (toast.getLocalBounds(), true, 1.0f).getPixelAt (6, toast.getHeight() / 2); };
        toast.show ("Session saved."); check (! toast.isError() && colour() == ixi::ui::slate800, "Toast: a normal message");
        now += 2600; toast.update(); check (! toast.isVisible(), "Toast: gone after 2.4 s");
        toast.show ("Missing: kick.wav", true); check (toast.isError() && colour() == ixi::ui::rose, "Toast: an error is red");
        toast.show ("Sample loaded."); now += 2300; toast.update(); check (toast.text.startsWith ("Missing"), "Toast: a normal message waits");
        now += 200; toast.update(); check (toast.text == "Sample loaded." && ! toast.isError(), "Toast: and is shown after 2.4 s");
        toast.show ("Missing: a.wav", true); now += 4900; toast.update(); check (toast.isVisible() && toast.isError(), "Toast: an error stays 5 s");
        toast.show ("Could not read b.wav.", true); check (toast.text.startsWith ("Could"), "Toast: another error replaces it at once");
        now += 5200; toast.update(); check (! toast.isVisible(), "Toast: the error goes too");
        toast.show ("Session \"night\" loaded. Missing: kick.wav", true); field.setVisible (true);
        const auto shot = field.createComponentSnapshot (field.getLocalBounds(), true, 2.0f);
        const auto f = out.getChildFile ("toast_error.png"); f.deleteFile(); juce::FileOutputStream os (f); juce::PNGImageFormat().writeImageToStream (shot, os);
    }
    // UI snapshot
    ixi::ui::IxiLookAndFeel lnf; juce::LookAndFeel::setDefaultLookAndFeel (&lnf);
    ixi::SessionRow row ("Slicer");
    row.setSessions ({ "slicer-drums-2026", "b" }, 0);
    const auto inRow = [&row] { int n = 0; for (auto* c : row.getChildren()) n += c->isVisible() ? 1 : 0; return n; };
    check (inRow() == 6, "no reset to default in the Session rows, nor save with sounds until the app has it");
    row.setSaveWithSounds ([] {});
    check (inRow() == 7, "save with sounds, when the app has it");
    row.setNewSessionTooltip ("Start from scratch: removes the samples");
    bool tipFound = false;
    for (auto* c : row.getChildren()) if (auto* t = dynamic_cast<juce::TooltipClient*> (c)) tipFound = tipFound || t->getTooltip() == "Start from scratch: removes the samples";
    check (tipFound, "the app's own tooltip for new session");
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
        // nothing selected: a text in place of the waveform and the handles, and no mouse
        const auto at = [&rs] (float x) { return rs.createComponentSnapshot (rs.getLocalBounds()).getPixelAt ((int) (x * 262.0f), 21 + 4); };
        const auto handle = at (0.25f);
        const auto wave = rs.createComponentSnapshot (rs.getLocalBounds());
        rs.setVisible (true);   // getComponentAt finds nothing in a hidden one
        check (rs.getComponentAt (130, 34) == &rs.editor, "Region: the mouse reaches the waveform");
        rs.setHint ("Select a pad");
        check (handle == ixi::ui::slate900 && at (0.25f) == ixi::ui::slate100, "Region: the hint hides the handles");
        check (rs.getComponentAt (130, 34) == nullptr && rs.getComponentAt (242, 9) == nullptr, "Region: the hint takes no mouse, nor does Full");
        juce::FileOutputStream hintPng (out.getChildFile ("region_hint.png")); hintPng.setPosition (0); hintPng.truncate();
        juce::PNGImageFormat().writeImageToStream (rs.createComponentSnapshot (rs.getLocalBounds(), true, 3.0f), hintPng);
        rs.setHint ({});
        check (at (0.25f) == handle && rs.getComponentAt (130, 34) == &rs.editor, "Region: without the hint, as before");
        const auto again = rs.createComponentSnapshot (rs.getLocalBounds());
        bool same = true;
        for (int y = 0; y < again.getHeight(); ++y) for (int x = 0; x < again.getWidth(); ++x) same = same && again.getPixelAt (x, y) == wave.getPixelAt (x, y);
        check (same, "Region: the same picture as before the hint");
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
        {
            ixi::ui::IxiLookAndFeel menuLook;
            check (menuLook.findColour (juce::PopupMenu::headerTextColourId).getBrightness() < 0.3f, "Menus: the header is seen on white");
        }
        {   // Panel and Full Screen: icons without text
            struct Bar : juce::Component { void paint (juce::Graphics& g) override { g.fillAll (juce::Colours::white); } } bar;
            ixi::ui::StyledButton help ("Help"), panel, full;
            for (auto* b : { &help, &panel, &full }) bar.addAndMakeVisible (b);
            bar.setSize (150, 40);
            help.setBounds (10, 6, 52, 28);
            panel.setBounds (70, 6, ixi::ui::kIconButtonWidth, 28);
            full.setBounds (110, 6, ixi::ui::kIconButtonWidth, 28);
            ixi::ui::setFullScreenButton (full);
            auto ink = [&bar] (juce::Rectangle<int> r)   // dark pixels, and whether they are centred
            {
                const auto shot = bar.createComponentSnapshot (bar.getLocalBounds());
                int n = 0; juce::Rectangle<int> box;
                for (int y = r.getY() + 3; y < r.getBottom() - 3; ++y)
                    for (int x = r.getX() + 3; x < r.getRight() - 3; ++x)
                        if (shot.getPixelAt (x, y).getBrightness() < 0.6f) { ++n; box = box.isEmpty() ? juce::Rectangle<int> (x, y, 1, 1) : box.getUnion ({ x, y, 1, 1 }); }
                return std::make_pair (n, box.getCentre().getDistanceFrom (r.getCentre()));
            };
            ixi::ui::setPanelButton (panel, false);
            const auto hidden = ink (panel.getBounds());
            check (panel.getTitle() == "Show Panel" && panel.getTooltip() == "Show the panel", "Panel button: hidden, it says show");
            ixi::ui::setPanelButton (panel, true);
            const auto shown = ink (panel.getBounds());
            check (panel.getTitle() == "Hide Panel" && panel.getButtonText().isEmpty(), "Panel button: shown, it says hide, without text");
            check (hidden.first > 20 && shown.first > hidden.first + 15, "Panel button: filled while the panel is shown");
            check (shown.second <= 2 && hidden.second <= 2, "Panel button: the icon is centred");
            const auto corners = ink (full.getBounds());
            check (corners.first > 12 && corners.second <= 2 && full.getTitle() == "Full Screen", "Full Screen button: drawn and centred");
            const auto f = out.getChildFile ("top-bar-icons.png");
            f.deleteFile(); juce::FileOutputStream os (f);
            juce::PNGImageFormat().writeImageToStream (bar.createComponentSnapshot (bar.getLocalBounds(), true, 4.0f), os);
        }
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
    // Pitch Range: two round thumbs, like the one of every other slider
    {
        juce::Viewport view; juce::Component content; juce::Slider vol (juce::Slider::LinearHorizontal, juce::Slider::NoTextBox);
        view.setSize (200, 100); content.setSize (180, 600); vol.setBounds (10, 40, 150, 20); vol.setRange (0.0, 1.0); vol.setValue (0.5);
        content.addAndMakeVisible (vol); view.setViewedComponent (&content, false);
        auto turn = [&vol]
        {
            const auto now = juce::Time::getCurrentTime();
            juce::MouseWheelDetails w; w.deltaX = 0.0f; w.deltaY = -0.5f; w.isReversed = w.isSmooth = w.isInertial = false;
            vol.mouseWheelMove (juce::MouseEvent (juce::Desktop::getInstance().getMainMouseSource(), { 20.0f, 10.0f }, {}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                                                  &vol, &vol, now, { 20.0f, 10.0f }, now, 1, false), w);
        };
        turn();
        check (! juce::exactlyEqual (vol.getValue(), 0.5) && view.getViewPositionY() == 0, "wheel over a slider: JUCE's default changes the value");
        vol.setValue (0.5); ixi::ui::wheelOnlyScrolls (view); turn();
        check (juce::exactlyEqual (vol.getValue(), 0.5) && view.getViewPositionY() > 0, "wheel over a slider: it scrolls the panel, the value stays");
    }
    {
        ixi::ui::IxiLookAndFeel lf; juce::Slider range (juce::Slider::TwoValueHorizontal, juce::Slider::NoTextBox);
        range.setLookAndFeel (&lf); range.setRange (-36, 36, 1); range.setMinAndMaxValues (-12, 12); range.setSize (200, 20);
        const auto shot = range.createComponentSnapshot (range.getLocalBounds(), true, 1.0f);
        const auto f = out.getChildFile ("pitch_range.png"); f.deleteFile();
        { juce::FileOutputStream os (f); juce::PNGImageFormat().writeImageToStream (range.createComponentSnapshot (range.getLocalBounds(), true, 3.0f), os); }
        auto dark = [&] (int x, int y) { const auto c = shot.getPixelAt (x, y); return c.getAlpha() > 200 && c.getBrightness() < 0.35f; };
        const int lo = juce::roundToInt (range.getPositionOfValue (-12)), hi = juce::roundToInt (range.getPositionOfValue (12));
        bool ok = true;
        for (int x : { lo, hi }) ok = ok && dark (x, 6) && dark (x, 14) && ! dark (x - 5, 5) && ! dark (x + 5, 15);
        check (ok && dark ((lo + hi) / 2, 10) && ! dark (lo - 12, 10), "two thumbs: round, with the track dark between them");
        range.setLookAndFeel (nullptr);
    }
    // cards that fold (guide §3)
    {
        ixi::ui::FoldHead head ("Sampling"); int toggles = 0; head.onToggle = [&] { ++toggles; };
        head.setOpen (false); check (! head.isOpen() && head.getTextEnd() > ixi::ui::FoldHead::kText, "FoldHead: closed");
        juce::Component meter; head.alsoOn (meter);
        check (! head.getMouseClickGrabsKeyboardFocus() && ! meter.getMouseClickGrabsKeyboardFocus(), "FoldHead: the clicks leave the keyboard focus alone");
        juce::ignoreUnused (toggles);
    }
    // the user's image behind the field (guide §3)
    {
        auto isRed = [] (juce::Colour c) { return c.getRed() > 200 && c.getBlue() < 80; };
        juce::Image im (juce::Image::RGB, 160, 80, true, juce::SoftwareImageType());
        { juce::Graphics g (im); g.fillAll (juce::Colours::blue); g.setColour (juce::Colours::red); g.fillRect (0, 0, 80, 80); }
        juce::MemoryOutputStream jpg; juce::JPEGImageFormat().writeImageToStream (im, jpg);
        const juce::uint8 app1[] = { 0xff, 0xe1, 0, 34, 'E', 'x', 'i', 'f', 0, 0, 'M', 'M', 0, 42, 0, 0, 0, 8, 0, 1, 1, 0x12, 0, 3, 0, 0, 0, 1, 0, 6, 0, 0, 0, 0, 0, 0 };
        juce::MemoryBlock photo (jpg.getData(), 2); photo.append (app1, sizeof (app1));
        photo.append (juce::addBytesToPointer (jpg.getData(), 2), jpg.getDataSize() - 2);
        const auto f = out.getChildFile ("phone.jpg"); f.replaceWithData (photo.getData(), photo.getSize());
        const auto p = ixi::BackImage::load (f);
        check (p.ok() && p.image.getWidth() == 80 && p.image.getHeight() == 160 && isRed (p.image.getPixelAt (40, 20)), "BackImage: a phone's photo stands upright");
        const auto q = ixi::BackImage::unpack ("data:image/jpeg;base64," + juce::Base64::toBase64 (photo.getData(), photo.getSize()));
        check (q.ok() && q.image.getHeight() == 160, "BackImage: the copy inside an older session still opens");
        juce::Image wide (juce::Image::RGB, 6000, 300, true, juce::SoftwareImageType());
        const auto big = out.getChildFile ("wide.png"); big.deleteFile();
        { juce::FileOutputStream os (big); juce::PNGImageFormat().writeImageToStream (wide, os); }
        const auto w = ixi::BackImage::load (big);
        check (w.ok() && w.image.getWidth() == 3840 && w.image.getHeight() == 192 && w.brightness < 0.01f && w.cover > 0.99f, "BackImage: no larger than a screen needs");
        const auto bad = out.getChildFile ("bad.png"); bad.replaceWithText ("not a picture");
        // a score: thin lines weigh the same wherever they fall
        {
            juce::Image score (juce::Image::RGB, 3300, 2550, false, juce::SoftwareImageType());
            { juce::Graphics g (score); g.fillAll (juce::Colours::white); g.setColour (juce::Colours::black); for (int y = 20; y + 25 < 2550; y += 25) g.fillRect (0, y, 3300, 2); }
            const auto sf = out.getChildFile ("score.png"); sf.deleteFile();
            { juce::FileOutputStream os (sf); juce::PNGImageFormat().writeImageToStream (score, os); }
            auto t0 = juce::Time::getMillisecondCounterHiRes();
            const auto pic = ixi::BackImage::load (sf);
            std::cout << "  score: load " << juce::Time::getMillisecondCounterHiRes() - t0 << " ms" << std::endl;
            for (bool crop : { false, true })
                for (int fh : { 740, 1400 })
                {
                    juce::Image field (juce::Image::RGB, fh * 3300 / 2550, fh, false, juce::SoftwareImageType());
                    ixi::BackImage::Scaled kept;
                    t0 = juce::Time::getMillisecondCounterHiRes();
                    { juce::Graphics g (field); g.fillAll (juce::Colours::white); ixi::BackImage::draw (g, field.getBounds().toFloat(), pic.image, 1.0f, crop, kept); }
                    const auto ms = juce::Time::getMillisecondCounterHiRes() - t0;
                    const auto first = kept.fitted;
                    t0 = juce::Time::getMillisecondCounterHiRes();
                    { juce::Graphics g (field); g.fillAll (juce::Colours::white); ixi::BackImage::draw (g, field.getBounds().toFloat(), pic.image, 1.0f, crop, kept); }
                    const auto again = juce::Time::getMillisecondCounterHiRes() - t0;
                    check (first.isValid() && kept.fitted == first, "BackImage: drawn again without scaling it again");
                    double lo = 1e9, hi = 0;
                    for (int y = 20; y + 25 < 2550; y += 25)
                    {
                        const double k = fh / 2550.0; double ink = 0;
                        for (int r = juce::roundToInt ((y - 11.5) * k); r < juce::roundToInt ((y + 13.5) * k); ++r) ink += 1.0 - field.getPixelAt (field.getWidth() / 2, r).getBrightness();
                        lo = juce::jmin (lo, ink); hi = juce::jmax (hi, ink);
                    }
                    std::cout << "  score at " << fh << (crop ? " crop" : "") << ": ink " << lo << " to " << hi << ", " << ms << " ms, again " << again << " ms" << std::endl;
                    check (lo > 0 && hi / lo < 1.15, "BackImage: the lines of a score weigh the same");
                }
            sf.deleteFile();
        }
        // crop keeps the middle, stretch keeps the corners; on a 2x screen too; transparent parts let the background through
        {
            juce::Image strip (juce::Image::ARGB, 300, 100, true, juce::SoftwareImageType());
            { juce::Graphics g (strip); g.setColour (juce::Colours::red); g.fillRect (0, 0, 100, 100); g.setColour (juce::Colours::blue); g.fillRect (100, 0, 100, 100); }
            for (float k : { 1.0f, 2.0f })
            {
                ixi::BackImage::Scaled kept;   // the same one for both: it must notice the change of fit
                juce::Image a (juce::Image::RGB, (int) (60 * k), (int) (60 * k), false, juce::SoftwareImageType()), b = a.createCopy();
                { juce::Graphics g (a); g.fillAll (juce::Colours::white); g.addTransform (juce::AffineTransform::scale (k)); ixi::BackImage::draw (g, { 0, 0, 60, 60 }, strip, 1.0f, true, kept); }
                { juce::Graphics g (b); g.fillAll (juce::Colours::white); g.addTransform (juce::AffineTransform::scale (k)); ixi::BackImage::draw (g, { 0, 0, 60, 60 }, strip, 1.0f, false, kept); }
                auto at = [k] (const juce::Image& shown, int x) { return shown.getPixelAt ((int) ((float) x * k), (int) (30 * k)); };
                check (at (a, 4) == juce::Colours::blue && at (a, 55) == juce::Colours::blue, "BackImage: crop shows the middle");
                check (at (b, 4) == juce::Colours::red && at (b, 30) == juce::Colours::blue && at (b, 55) == juce::Colours::white, "BackImage: stretch shows it all");
            }
        }
        check (! ixi::BackImage::load (bad).ok() && ! ixi::BackImage::unpack ("x").ok(), "BackImage: damaged files are refused");
    }
    juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
    {
        ixi::ui::IxiLookAndFeel lf; ixi::ui::RangeSlider s; s.setLookAndFeel (&lf);
        s.setSize (300, 22); s.setRange (-36, 36, 1); s.setMinAndMaxValues (-12, 12, juce::dontSendNotification);
        int changes = 0, starts = 0, ends = 0;
        s.onValueChange = [&] { ++changes; }; s.onDragStart = [&] { ++starts; }; s.onDragEnd = [&] { ++ends; };
        auto drag = [&s] (double fromValue, float dx)
        {
            const auto now = juce::Time::getCurrentTime(); const juce::Point<float> a (s.getPositionOfValue (fromValue), 11.0f);
            auto ev = [&] (juce::Point<float> p) { return juce::MouseEvent (juce::Desktop::getInstance().getMainMouseSource(), p, juce::ModifierKeys::leftButtonModifier,
                                                                            0.5f, 0.0f, 0.0f, 0.0f, 0.0f, &s, &s, now, a, now, 1, true); };
            s.mouseDown (ev (a)); for (int i = 1; i <= 20; ++i) s.mouseDrag (ev ({ a.x + dx * (float) i / 20.0f, 11.0f })); s.mouseUp (ev ({ a.x + dx, 11.0f }));
        };
        const float semi = s.getPositionOfValue (1) - s.getPositionOfValue (0);
        drag (3, semi * 5);
        check (juce::exactlyEqual (s.getMinValue(), -7.0) && juce::exactlyEqual (s.getMaxValue(), 17.0) && changes == 5 && starts == 1 && ends == 1, "Pitch Range: dragging between the thumbs moves both");
        drag (3, 1000);
        check (juce::exactlyEqual (s.getMinValue(), 12.0) && juce::exactlyEqual (s.getMaxValue(), 36.0), "Pitch Range: it stops whole at the end");
        drag (20, 0);
        check (juce::exactlyEqual (s.getMinValue(), 12.0) && juce::exactlyEqual (s.getMaxValue(), 36.0), "Pitch Range: a click between the thumbs moves none");
        drag (12, -semi * 4);
        check (juce::exactlyEqual (s.getMinValue(), 8.0) && juce::exactlyEqual (s.getMaxValue(), 36.0), "Pitch Range: a thumb moves alone");
        s.setLookAndFeel (nullptr);
    }
    {
        // a panel in one component, with four cards of which the last three fold to their title line
        struct Panel : juce::Component
        {
            Panel()
            {
                for (int i = 0; i < 4; ++i)
                {
                    auto& t = titles[(size_t) i]; auto& b = bodies[(size_t) i];
                    addAndMakeVisible (t); addAndMakeVisible (b); b.setButtonText (juce::String ("body of ") + names[i]);
                    cards.add (names[i], { &b }, [this, i, &t, &b] (juce::Rectangle<int> r)
                    {
                        t.setBounds (r.withHeight (ixi::ui::FoldHead::kHeight));
                        b.setBounds (r.getX() + 10, r.getY() + 28, r.getWidth() - 20, 60 + 20 * i);
                        cards.separator (b.getBottom() + 4);
                        return b.getBottom() + 10;
                    });
                }
                cards.onHeight = [this] { lay(); };
                cards.onOrder = [this] { ++orders; saved = cards.getOrder(); };
                cards.onFold = [this] (const juce::String& n) { cards.setOpen (n, ! cards.isOpen (n)); lay(); };
                lay();
            }
            void lay() { ++lays; setSize (300, cards.layOut (8, 6, 284)); }
            void paint (juce::Graphics& g) override { g.fillAll (ixi::ui::panel); cards.paint (g); }
            void paintOverChildren (juce::Graphics& g) override { cards.paintOver (g); }
            const char* names[4] = { "pad", "smp", "sess", "set" };
            std::array<ixi::ui::FoldHead, 4> titles { ixi::ui::FoldHead ("Pad"), ixi::ui::FoldHead ("Sampling"), ixi::ui::FoldHead ("Sessions"), ixi::ui::FoldHead ("Settings") };
            std::array<ixi::ui::StyledButton, 4> bodies;
            ixi::ui::CardStack cards { *this };
            juce::StringArray saved;
            int orders = 0, lays = 0;
        } p;
        auto& c = p.cards;
        juce::Viewport view; view.setViewedComponent (&p, false); view.setSize (310, 200);
        auto shown = [&c] { return c.getShown().joinIntoString (" "); };
        auto event = [&c] (const char* which, float y, int clicks, bool left)
        {
            auto* g = c.getGrip (which); const auto now = juce::Time::getCurrentTime();
            return juce::MouseEvent (juce::Desktop::getInstance().getMainMouseSource(), { 36.0f, y }, left ? juce::ModifierKeys::leftButtonModifier : juce::ModifierKeys::rightButtonModifier,
                                     0.5f, 0.0f, 0.0f, 0.0f, 0.0f, g, g, now, { 36.0f, 9.0f }, now, clicks, true);
        };
        int pointer = 0; c.pointerY = [&pointer] { return pointer; };
        auto take = [&] (const char* which, int to, bool left = true) { pointer = to; c.getGrip (which)->mouseDown (event (which, 9.0f, 1, left)); c.getGrip (which)->mouseDrag (event (which, 40.0f, 1, left)); };
        auto drop = [&] (const char* which) { c.getGrip (which)->mouseUp (event (which, 40.0f, 1, true)); };
        check (shown() == "pad smp sess set" && c.getOrder().isEmpty() && c.getBounds ("smp").getY() == c.getBounds ("pad").getBottom() + 6 && p.getHeight() == c.getBounds ("set").getBottom() + 6,
               "cards: at first, the order of the app, one under the other");
        take ("set", 2);
        {
            const auto f = out.getChildFile ("cards_drag.png"); f.deleteFile(); juce::FileOutputStream os (f);
            juce::PNGImageFormat().writeImageToStream (p.createComponentSnapshot (p.getLocalBounds(), true, 2.0f), os);
        }
        drop ("set");
        check (shown() == "set pad smp sess" && p.saved.joinIntoString (" ") == shown() && p.orders == 1 && c.getBounds ("set").getY() == 6 && p.titles[3].getY() == 6, "cards: SETTINGS dragged to the top, and the app is told");
        take ("set", 100000); drop ("set");
        check (shown() == "pad smp sess set" && p.saved.isEmpty() && view.getViewPositionY() > 0, "cards: back to the end, where the panel scrolls; the order of the app is saved as none");
        view.setViewPosition (0, 0);
        take ("smp", c.getBounds ("smp").getY() + 5); drop ("smp");
        take ("smp", 2, false); drop ("smp");
        check (shown() == "pad smp sess set" && p.orders == 2, "cards: dropped in its place, or with the right button, nothing moves");
        take ("smp", 2);
        const bool cancelled = c.cancelDrag() && ! c.cancelDrag();
        c.getGrip ("smp")->mouseDrag (event ("smp", 60.0f, 1, true)); drop ("smp");
        check (cancelled && shown() == "pad smp sess set" && p.orders == 2, "cards: Esc lets it go, and the same drag does not take it again");
        const int tall = p.getHeight();
        c.getGrip ("sess")->mouseDoubleClick (event ("sess", 9.0f, 2, true));
        check (! c.isOpen ("sess") && c.getBounds ("sess").getHeight() == ixi::ui::FoldHead::kClosed && p.bodies[2].getBounds().isEmpty() && p.titles[2].getHeight() > 0 && p.getHeight() < tall,
               "cards: a double-click on the bar closes the card, only the title line stays");
        c.getGrip ("sess")->mouseDoubleClick (event ("sess", 9.0f, 2, true));
        check (c.isOpen ("sess") && p.getHeight() == tall && ! p.bodies[2].getBounds().isEmpty(), "cards: and opens it again");
        c.setOrder ({ "set", "gone", "pad", "set" });
        check (shown() == "set pad smp sess", "cards: a saved order with a name that is gone, one twice and two that it does not know");
        const int before = p.lays;
        c.setOrder ({ "set", "pad", "smp", "sess" });
        check (p.lays == before, "cards: the same order lays nothing out again");
        c.setOrder ({});
        check (shown() == "pad smp sess set" && c.getOrder().isEmpty() && p.orders == 2, "cards: reset to default, the order of the app");
    }
    for (const double rate : { 44100.0, 48000.0, 96000.0 })
    {
        const int late = ixi::Limiter::latency (rate), len = (int) rate * 2;
        // a sine of `amp`, louder (x `burst`) in the third fifth, in blocks of changing size
        auto run = [&] (double amp, double burst, bool on, std::vector<float>& in, std::vector<float>& outL)
        {
            ixi::Limiter lim; lim.prepare (rate); lim.on = on;
            in.resize ((size_t) len);
            for (int i = 0; i < len; ++i) in[(size_t) i] = (float) (amp * (i * 5 / len == 2 ? burst : 1.0) * std::sin (0.031 * i));
            outL = in; auto outR = in;
            for (int at = 0, b = 1; at < len; b = b * 7 % 509 + 1) { const int n = juce::jmin (b, len - at); lim.process (&outL[(size_t) at], &outR[(size_t) at], n); at += n; }
            return outL == outR;
        };
        auto same = [&] (const std::vector<float>& in, const std::vector<float>& o, int from)
        {
            for (int i = juce::jmax (from, late); i < len; ++i) if (! juce::exactlyEqual (o[(size_t) i], in[(size_t) (i - late)])) return false;
            return true;
        };
        auto peak = [] (const std::vector<float>& o) { float p = 0; for (float x : o) p = juce::jmax (p, std::abs (x)); return p; };
        std::vector<float> in, o;
        const juce::String hz (juce::String ((int) rate) + ": ");
        const bool alike = run (0.99, 1.0, true, in, o);
        check (alike && same (in, o, 0), ("limiter " + hz + "under 0 dBFS, the same sound, only late").toRawUTF8());
        run (0.5, 8.0, true, in, o);
        check (peak (o) <= 1.00001f && peak (o) > 0.9f, ("limiter " + hz + "12 dB over: never over 0 dBFS, and not lower than needed").toRawUTF8());
        run (0.5, 8.0, false, in, o);
        check (same (in, o, 0), ("limiter " + hz + "off: untouched, as late").toRawUTF8());
        ixi::Limiter lim; lim.prepare (rate);
        std::vector<float> a ((size_t) rate * 30, 0.5f); a[100] = 4.0f;
        lim.process (a.data(), nullptr, (int) a.size());
        check (juce::exactlyEqual (a.back(), 0.5f) && ! lim.acting() && ! lim.empty(), ("limiter " + hz + "after a peak it goes back all the way; mono").toRawUTF8());
        // it does not pump: peaks 6 dB over, 4 a second, on a steady sound. Between them the volume hardly comes up
        {
            ixi::Limiter p; p.prepare (rate);
            std::vector<float> s ((size_t) rate * 6, 0.25f);
            for (size_t i = 0; i < s.size(); ++i) if (i % (size_t) (rate / 4) < (size_t) (rate / 20)) s[i] = 2.0f;
            p.process (s.data(), nullptr, (int) s.size());
            float lo = 1.0f, hi = 0.0f;
            for (size_t i = (size_t) (rate * 4); i < s.size(); ++i) if (s[i] < 0.3f) { lo = juce::jmin (lo, s[i]); hi = juce::jmax (hi, s[i]); }
            check (hi / lo < 1.26f, ("limiter " + hz + "between peaks the volume moves less than 2 dB: " + juce::String (juce::Decibels::gainToDecibels (hi / lo), 2)).toRawUTF8());
        }
        {
            ixi::Limiter p; p.prepare (rate);
            std::vector<float> s ((size_t) rate * 6, 3.0f);   // 9.5 dB over for 5 s, then switched off
            const size_t off = (size_t) rate * 5;
            p.process (s.data(), nullptr, (int) off);
            p.on = false;
            p.process (s.data() + off, nullptr, (int) (s.size() - off));
            check (s[off - 1] < 1.01f && s.back() > 3.0f * 0.891f, ("limiter " + hz + "switched off, the volume is back within 1 s").toRawUTF8());
            const float most = p.takeReductionDb();
            ixi::Limiter busy; busy.prepare (rate);
            std::vector<float> loud ((size_t) rate * 2, 3.0f), hush ((size_t) rate, 0.0f), low ((size_t) rate / 10, 0.1f);
            busy.process (loud.data(), nullptr, (int) loud.size());
            std::vector<float> tail ((size_t) late + 1, 0.0f); busy.process (tail.data(), nullptr, late + 1); busy.takeReductionDb();   // what was still inside
            busy.process (hush.data(), nullptr, (int) hush.size());
            const bool silent = juce::exactlyEqual (busy.takeReductionDb(), 0.0f);
            busy.process (low.data(), nullptr, (int) low.size());
            check (silent && busy.takeReductionDb() < -0.5f, ("limiter " + hz + "after many peaks: nothing to say in silence, and again with sound").toRawUTF8());
            std::vector<float> calm (4800, 0.1f);   // for a limiter of its own: what the other one gives back still has its last loud 3 ms
            ixi::Limiter q; q.prepare (rate); q.process (calm.data(), nullptr, (int) calm.size());
            check (std::abs (most + 9.54f) < 0.1f && juce::exactlyEqual (q.takeReductionDb(), 0.0f), ("limiter " + hz + "it says how much it takes off, and 0 when nothing").toRawUTF8());
        }
        {
            // a broken file: absurd values, a NaN, an infinity. Never over 0 dBFS, nothing that is not a number, and then the sound comes back
            ixi::Limiter p; p.prepare (rate);
            std::vector<float> s ((size_t) rate * 30, 0.5f);
            s[1000] = 1.0e30f; s[1001] = -3.0e38f; s[1010] = 12345.0f; s[5000] = std::numeric_limits<float>::quiet_NaN(); s[6000] = std::numeric_limits<float>::infinity();
            p.process (s.data(), nullptr, (int) s.size());
            bool fine = true;
            for (float x : s) fine = fine && std::isfinite (x) && std::abs (x) <= 1.00001f;
            check (fine && juce::exactlyEqual (s.back(), 0.5f), ("limiter " + hz + "absurd values, never over 0 dBFS (peak " + juce::String (peak (s), 6) + ")").toRawUTF8());
        }
        std::vector<float> z ((size_t) late + 1, 0.0f); lim.process (z.data(), nullptr, (int) z.size());
        check (lim.empty(), ("limiter " + hz + "empty after its 3 ms").toRawUTF8());
    }
    {
        // reading faster than recorded: the tones that no longer fit are not heard, those that fit keep their level
        static const ixi::CleanReader reader;
        const double turn = juce::MathConstants<double>::twoPi;
        auto level = [&] (double part, double rate)   // a tone at `part` of the sample rate, against its own level, in dB
        {
            const int n = 8192;
            std::vector<float> in ((size_t) (n * rate) + 600);
            for (size_t i = 0; i < in.size(); ++i) in[i] = (float) std::sin (turn * part * (double) i);
            double sum = 0;
            for (int i = 0; i < n; ++i)
            {
                float l = 0, r = 0;
                reader.read (in.data(), in.data(), (int) in.size(), 300 + i * rate, rate, l, r, [] (int, float& x, float& y) { x = y = 0; });
                sum += (double) l * l;
            }
            return 10.0 * std::log10 (2.0 * sum / n + 1.0e-20);
        };
        const double folds = juce::jmax (level (0.29, 2.0), level (0.2, 4.0), level (0.3, 8.0)), fits = level (0.18, 2.0);
        check (folds < -55 && std::abs (fits) < 0.5, ("clean reader: what does not fit " + juce::String (folds, 1) + " dB, what fits " + juce::String (fits, 2) + " dB").toRawUTF8());
        check (juce::exactlyEqual (ixi::CleanReader::mix (1.0), 0.0f) && juce::exactlyEqual (ixi::CleanReader::mix (-1.2), 1.0f), "clean reader: nothing at the original pitch, all of it from 1.1");

        // past its end a sound goes on with its last period; in reverse, before its beginning
        std::vector<float> tone (48137);
        const double w = turn * 55.0 / 48000.0;
        for (size_t i = 0; i < tone.size(); ++i) tone[i] = (float) std::sin (w * (double) i);
        const int len = (int) tone.size();
        ixi::LoopEnds ends; ends.make (tone.data(), tone.data(), len, 48000.0);
        double off = 0;
        for (int i = 0; i < 2400; ++i)
            for (const int k : { len + i, -1 - i })
            {
                float l = 0, r = 0;
                ends.sample (tone.data(), tone.data(), len, k, l, r);
                off = juce::jmax (off, std::abs (l - std::sin (w * k)));
            }
        check (off < 0.05, ("loop ends: a low tone goes on as it was (" + juce::String (off, 3) + " off at the most)").toRawUTF8());
        const int more = ends.stretch (tone.data(), tone.data(), len, 0, 40000, false, 48000.0);   // 45.83 periods: 145 samples to the next one
        check (std::abs (more - 145) <= 2, ("loop ends: the pass is stretched to a whole number of waves (" + juce::String (more) + ")").toRawUTF8());

        juce::Random random (7);
        bool fine = true;
        for (int k = 0; k < 600; ++k)
        {
            const int n = k % 2 == 0 ? random.nextInt (8) : random.nextInt (6000);
            std::vector<float> any ((size_t) n);
            for (auto& x : any) x = random.nextFloat() * 2.0f - 1.0f;
            ixi::LoopEnds e;
            if (k % 5 != 0) e.make (any.data(), any.data(), n, 48000.0);
            for (const int at : { n, n + 1, n + random.nextInt (90000), -1, -2 - random.nextInt (90000) })
            {
                float l = 0, r = 0;
                e.sample (any.data(), any.data(), n, at, l, r);
                fine = fine && std::isfinite (l) && std::abs (l) <= 3.0f && juce::exactlyEqual (l, r);
            }
        }
        check (fine, "loop ends: any length, any place");
    }
    std::cout << (fails == 0 ? "ALL TEMPLATE CHECKS PASSED" : "FAILED") << std::endl;
    return fails;
}
