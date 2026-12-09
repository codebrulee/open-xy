// The third send's capability (docs/extensions.md#third-send): Aux 5's Input gains a send
// position, above main out, on which the track runs every track's aux send through a send
// effect, as FX I and II run theirs. The SDK owns every firmware site: the audio path, the
// effect host, the effect's controls and saved choice, and stock's FX and Input pages on Aux 5.
// One extension per build supplies its controls: what Aux 5's gestures do while its Input is on
// send. Experimental and source-level, as the other extension interfaces.
#pragma once
#include <opxy/types.hpp>

namespace opxy { namespace third_send {

// Aux 5's gestures while its Input is on send, on the main board (the aux controller).
const u32 shift_m1 = 0;         // Shift + M1, on any of the track's pages
const u32 shift_track_key = 1;  // Shift + Aux 5's track key
const u32 m1_again = 2;         // M1 while M1's page is already up (arriving on it shows the effect)
const u32 encoder1_press = 3;   // encoder 1's press while the Input page is up
const u32 gesture_count = 4;

// The two pages M1 shows on send: the chosen effect's (its own page, or stock's FX page) and
// stock's Input page, whose first encoder leaves send.
const u32 effect_page = 0, input_page = 1;

// ---------------------------------------------------------------- the extension supplies this
struct Controls {
    // A gesture (above); true when it took it. A gesture it leaves goes on as it would without
    // the capability: to stock, or to the SDK's other owners on Aux 5 (live input's page, the
    // input monitor's choice).
    bool (*gesture)(u32 gesture);
    // The effect list's title (1..15 printable characters) and the stock FX page's badge
    // beside "FX" (1..3 printable characters), as FX II's reads "II".
    const char* list_title;
    const char* badge;
};

constexpr u32 text_bytes(const char* text, u32 size = 0) {
    return !text || size == 16 || !text[size] ? size : text_bytes(text, size + 1);
}
constexpr bool printable(const char* text, u32 i = 0) {
    return !text[i] || (text[i] >= 0x20 && text[i] < 0x7f && printable(text, i + 1));
}
// The build checks the texts; a null gesture callback takes no gesture.
constexpr bool valid_controls(const Controls& controls) {
    return controls.list_title && controls.badge &&
        text_bytes(controls.list_title) >= 1 && text_bytes(controls.list_title) <= 15 &&
        text_bytes(controls.badge) >= 1 && text_bytes(controls.badge) <= 3 &&
        printable(controls.list_title) && printable(controls.badge);
}

// ---------------------------------------------------------------- the SDK offers these
// Main board, from gesture() or any later GUI-side callback; each acts on the current project.
u32 effect_count();                  // the effects this build lists: stock's send effects, then the collection's
const char* effect_label(u32 index); // as FX I and II's list names it, or null past effect_count()
u32 chosen();                        // the chosen effect's index; 0 (stock's delay) until one is chosen
bool choose(u32 index);              // chooses it, its controls at their defaults, saved with the project
bool open_list();                    // stock's list of the effects, titled list_title, on chosen(); a pick choose()s
bool bypassed();                     // the send is off: the track returns silence
void bypass(bool on);                // saved with the project, beside the choice
u32 page();                          // effect_page or input_page
void show(u32 page);                 // M1's page on send, from its next frame

}}
