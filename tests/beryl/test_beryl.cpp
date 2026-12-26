/* Types on simulated Beryl base and symbol layers and checks what reaches the computer.
 * "@" is the magic key of either layer. Combos, sentence case and the other layers are not
 * simulated. */

#include <map>
#include <string>
#include <vector>

#include "test_common.hpp"

extern "C" {
#include "../../keyboards/ferris/sweep/keymaps/jasmine/beryl.h"

// Same as in keymap.c
#define MAG_CTL LCTL_T(KC_F24)
#define SYM     1
#define SPC_SYM LT(SYM, KC_SPC)
#define SYM_MAG SAFE_RANGE

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    return process_beryl(keycode, record, MAG_CTL, SYM_MAG, SYM);
}
}

using testing::_;
using testing::AnyNumber;

namespace {

const std::string LETTERS = "abcdefghijklmnopqrstuvwxyz";
const std::string KEYS    = LETTERS + ".,'";

const std::vector<std::vector<uint16_t>> BASE = {
    {KC_K, KC_L, KC_D, KC_B, KC_V, KC_J, KC_DOT, KC_U, KC_O, KC_Y},
    {KC_H, LALT_T(KC_R), LSFT_T(KC_T), MAG_CTL, KC_G,
     KC_M, RCTL_T(KC_N), RSFT_T(KC_I), RALT_T(KC_A), KC_S},
    {KC_QUOT, LGUI_T(KC_Q), KC_P, KC_C, KC_W, KC_COMM, KC_F, KC_QUES, RGUI_T(KC_X), KC_Z},
    {KC_NO, KC_NO, KC_NO, KC_BSPC, SPC_SYM, KC_E, KC_NO, KC_NO, KC_NO, KC_NO},
};

const std::vector<std::vector<uint16_t>> SYMBOLS = {
    {KC_SCLN, KC_RPRN, KC_LPRN, KC_COMM, KC_PERC, KC_LABK, KC_RABK, KC_DLR, KC_QUOT, KC_EQL},
    {KC_COLN, KC_MINS, KC_SLSH, SYM_MAG, KC_PLUS, KC_BSLS, KC_LCBR, KC_RCBR, KC_DQUO, KC_DOT},
    {KC_EXLM, KC_HASH, KC_GRV, KC_ASTR, KC_TILD, KC_UNDS, KC_LBRC, KC_RBRC, KC_PIPE, KC_AMPR},
    {KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_SPC, KC_NO, KC_NO, KC_NO, KC_NO},
};

// How each symbol is written, "L" is the left arrow.
const std::map<uint16_t, char> SYMBOL_CHARS = {
    {KC_TILD, '~'}, {KC_ASTR, '*'},  {KC_SLSH, '/'}, {KC_DLR, '$'},  {KC_GRV, '`'},
    {KC_LABK, '<'}, {KC_RABK, '>'},  {KC_EQL, '='},  {KC_COLN, ':'}, {KC_EXLM, '!'},
    {KC_LPRN, '('}, {KC_DQUO, '"'},  {KC_RPRN, ')'}, {KC_DOT, '.'},  {KC_BSLS, '\\'},
    {KC_UNDS, '_'}, {KC_MINS, '-'},  {KC_LCBR, '{'}, {KC_RCBR, '}'}, {KC_PLUS, '+'},
    {KC_AMPR, '&'}, {KC_HASH, '#'},  {KC_SCLN, ';'}, {KC_COMM, ','}, {KC_PIPE, '|'},
    {KC_LBRC, '['}, {KC_RBRC, ']'},  {KC_QUOT, '\''}, {KC_PERC, '%'}, {KC_SPC, ' '},
    {KC_LEFT, 'L'},
};

char to_symbol(uint16_t keycode) {
    auto symbol = SYMBOL_CHARS.find(keycode);
    return symbol == SYMBOL_CHARS.end() ? '?' : symbol->second;
}

char to_char(uint8_t keycode) {
    if (keycode >= KC_A && keycode <= KC_Z) return 'a' + (keycode - KC_A);
    if (keycode == KC_DOT) return '.';
    if (keycode == KC_COMM) return ',';
    if (keycode == KC_QUOT) return '\'';
    if (keycode == KC_SPC) return ' ';
    return '#';
}

uint16_t to_tap_keycode(uint16_t keycode) {
    if (IS_QK_MOD_TAP(keycode)) return QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
    if (IS_QK_LAYER_TAP(keycode)) return QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
    return keycode;
}

class Beryl : public TestFixture {
   protected:
    TestDriver             driver;
    std::string            typed;
    std::vector<uint8_t>   held;
    uint8_t                last_mods  = 0;
    bool                   is_symbols = false;

    void SetUp() override {
        for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
            for (uint8_t col = 0; col < MATRIX_COLS; ++col) {
                add_key(KeymapKey(0, col, row, BASE[row][col]));
                add_key(KeymapKey(SYM, col, row, SYMBOLS[row][col]));
            }
        }
        EXPECT_CALL(driver, send_keyboard_mock(_))
            .Times(AnyNumber())
            .WillRepeatedly([this](report_keyboard_t &report) { record_new_keys(report); });
    }

    // A key counts as typed when it was not in the report before.
    void record_new_keys(const report_keyboard_t &report) {
        std::vector<uint8_t> now;
        for (uint8_t keycode : report.keys) {
            if (keycode == KC_NO) continue;
            now.push_back(keycode);
            if (std::find(held.begin(), held.end(), keycode) == held.end()) {
                bool is_shifted = (report.mods & MOD_MASK_SHIFT) != 0;
                typed += is_symbols ? to_symbol(is_shifted ? S(keycode) : keycode)
                                    : to_char(keycode);
                last_mods = report.mods;
            }
        }
        held = now;
    }

    KeymapKey key(char character) {
        for (const KeymapKey &candidate : keymap) {
            if (candidate.layer != 0) continue;
            bool is_match = character == '@'
                                ? candidate.code == MAG_CTL
                                : to_char(to_tap_keycode(candidate.code)) == character;
            if (is_match) return candidate;
        }
        ADD_FAILURE() << "no key for " << character;
        return keymap.front();
    }

    std::string type(const std::string &keys) {
        // Long enough that the last text no longer matters to adaptive keys.
        idle_for(ADAPTIVE_TERM + 1);
        typed.clear();
        for (char character : keys) {
            tap_key(key(character), 20);
            idle_for(20);
        }
        return typed;
    }

    // Types `keys`, then one more key with shift held on the home row of the other hand.
    std::string type_then_capital(const std::string &keys, char capital) {
        type(keys);
        KeymapKey letter   = key(capital);
        bool      is_left  = letter.position.col < 5;
        KeymapKey shift    = key(is_left ? 'i' : 't');

        shift.press();
        idle_for(TAPPING_TERM + 1);
        tap_key(letter);
        shift.release();
        run_one_scan_loop();
        return typed;
    }

    KeymapKey symbol_key(char character) {
        for (const KeymapKey &candidate : keymap) {
            if (candidate.layer != SYM) continue;
            bool is_match = character == '@' ? candidate.code == SYM_MAG
                                             : to_symbol(candidate.code) == character;
            if (is_match) return candidate;
        }
        ADD_FAILURE() << "no symbol key for " << character;
        return keymap.front();
    }

    // Types on the base layer, then holds the symbol layer and returns only what that types.
    std::string type_symbols(const std::string &base_keys, const std::string &symbol_keys) {
        type(base_keys);

        KeymapKey thumb(0, 4, 3, SPC_SYM);
        thumb.press();
        idle_for(TAPPING_TERM + 1);
        typed.clear();
        is_symbols = true;
        for (char character : symbol_keys) {
            tap_key(symbol_key(character), 20);
            idle_for(20);
        }
        is_symbols = false;
        thumb.release();
        run_one_scan_loop();
        return typed;
    }
};

TEST_F(Beryl, DoubleLettersOnTheMagicFinger) {
    EXPECT_EQ(type("bb"), "bb");
    EXPECT_EQ(type("cc"), "cc");
    EXPECT_EQ(type("gg"), "gg");
    EXPECT_EQ(type("vv"), "vv");
    EXPECT_EQ(type("ww"), "ww");
}

TEST_F(Beryl, MagicAfterPunctuation) {
    EXPECT_EQ(type(".@"), ".");
    EXPECT_EQ(type(",@"), ",");
    EXPECT_EQ(type("'@"), "'v");
}

TEST_F(Beryl, MagicAfterEveryLetter) {
    const std::map<char, std::string> rules = {
        {'i', "p"}, {'m', "."}, {'n', "f"}, {'r', "l"}, {'u', "i"}, {'y', "s"},
        // On the same finger as the magic key
        {'b', ""},  {'c', ""},  {'g', ""},  {'v', ""},  {'w', ""},
    };
    for (char letter : LETTERS) {
        auto        rule     = rules.find(letter);
        std::string expected = rule == rules.end() ? std::string(1, letter) : rule->second;
        EXPECT_EQ(type({' ', letter, '@'}), std::string(" ") + letter + expected);
    }
}

TEST_F(Beryl, MagicInWords) {
    EXPECT_EQ(type("les@"), "less");
    EXPECT_EQ(type("hrp@y"), "happy");
    EXPECT_EQ(type("shi@"), "ship");
    EXPECT_EQ(type("in@o"), "info");
    EXPECT_EQ(type("wor@d"), "world");
    EXPECT_EQ(type("bu@ld"), "build");
    EXPECT_EQ(type("i'@e"), "i've");
}

TEST_F(Beryl, AdaptiveInWords) {
    EXPECT_EQ(type("hrve"), "have");
    EXPECT_EQ(type("thrt"), "that");
    EXPECT_EQ(type("sae"), "say");
    EXPECT_EQ(type("buf"), "but");
    EXPECT_EQ(type("runh"), "run.");
    EXPECT_EQ(type("thenr"), "then,");
}

// The letter before counts as typed, not as pressed: "a" "e" types "ay".
TEST_F(Beryl, MagicSeesAdaptedLetters) {
    EXPECT_EQ(type("sae@"), "says");
    EXPECT_EQ(type("ha@"), "hrl");
    EXPECT_EQ(type("uf@"), "utt");
}

TEST_F(Beryl, CapitalsAreNotAdapted) {
    const std::vector<std::string> pairs = {
        "ae", "ay", "ha", "hr", "nh", "nr", "uf", "ut",
    };
    for (const std::string &pair : pairs) {
        EXPECT_EQ(type_then_capital({pair[0]}, pair[1]), pair);
        EXPECT_NE(last_mods & MOD_MASK_SHIFT, 0) << pair;
    }
}

TEST_F(Beryl, OneShotCapitalsAreNotAdapted) {
    type("n");
    add_oneshot_mods(MOD_BIT(KC_LSFT));
    tap_key(key('h'));

    EXPECT_EQ(typed, "nh");
    EXPECT_NE(last_mods & MOD_MASK_SHIFT, 0);
}

// "onHay", only the capital itself is left alone.
TEST_F(Beryl, AdaptsAgainAfterACapital) {
    type_then_capital("n", 'h');
    tap_key(key('r'));
    idle_for(20);
    tap_key(key('e'));
    EXPECT_EQ(typed, "nhay");
}

// Every pair of keys, so a swap that is missing or not in the layout is noticed.
TEST_F(Beryl, AdaptiveAfterEveryKey) {
    const std::map<std::string, char> rules = {
        {"ae", 'y'}, {"ay", 'e'}, {"ha", 'r'}, {"hr", 'a'}, {"nh", '.'},
        {"n.", 'h'}, {"nr", ','}, {"n,", 'r'}, {"uf", 't'}, {"ut", 'f'},
    };
    for (char first : KEYS) {
        for (char second : KEYS) {
            std::string pair     = {first, second};
            auto        rule     = rules.find(pair);
            std::string expected = {first, rule == rules.end() ? second : rule->second};
            EXPECT_EQ(type(pair), expected) << "typed " << pair;
        }
    }
}

// "?" is shift and slash, so it reads as "#" here.
TEST_F(Beryl, QuestionMark) {
    type("n");
    tap_key(KeymapKey(0, 7, 2, KC_QUES));
    EXPECT_EQ(typed, "n#");
    EXPECT_NE(last_mods & MOD_MASK_SHIFT, 0);

    idle_for(20);
    tap_key(key('@'));
    EXPECT_EQ(typed, "n#");
}

TEST_F(Beryl, AdaptiveEndsAfterAPause) {
    type("n");
    idle_for(ADAPTIVE_TERM + 1);
    tap_key(key('h'));
    EXPECT_EQ(typed, "nh");
}

TEST_F(Beryl, ShortcutsAreNotAdapted) {
    type("n");
    KeymapKey control = key('@');
    control.press();
    idle_for(TAPPING_TERM + 1);
    tap_key(key('h'));
    control.release();
    run_one_scan_loop();

    EXPECT_EQ(typed, "nh");
    EXPECT_EQ(last_mods, MOD_BIT(KC_LCTL));
}

TEST_F(Beryl, EverySymbolTypesItself) {
    const std::string symbols = "~*/$`<>=:!(\").\\_-{}+&#;,|[]'% ";
    for (char symbol : symbols) {
        EXPECT_EQ(type_symbols("", {symbol}), std::string(1, symbol));
    }
}

TEST_F(Beryl, SymbolMagicAfterEverySymbol) {
    const std::map<char, std::string> rules = {
        {' ', "= "}, {'!', "= "}, {'=', "= "}, {'&', "& "}, {'|', "| "}, {'"', ", "}, {')', " {"},
        {']', ";"},  {'}', ";"},  {'(', ")"},  {'[', "]"},  {'{', "}"},
        // On the same finger as the magic key
        {'*', ""},   {',', ""},   {'%', ""},   {'+', ""},   {'~', ""},
    };
    const std::string symbols = "~*/$`<>=:!(\").\\_-{}+&#;,|[]'% ";
    for (char symbol : symbols) {
        auto        rule     = rules.find(symbol);
        std::string expected = rule == rules.end() ? std::string(1, symbol) : rule->second;
        EXPECT_EQ(type_symbols("", {symbol, '@'}), symbol + expected);
    }
}

TEST_F(Beryl, SymbolMagicAssignsAfterLetters) {
    for (char letter : LETTERS) {
        EXPECT_EQ(type_symbols({letter}, "@"), " = ");
    }
}

TEST_F(Beryl, SymbolMagicFollowsItsOwnOutput) {
    EXPECT_EQ(type_symbols("", ")@@"), ") {}");
    EXPECT_EQ(type_symbols("", ":@@"), ":::");
}

TEST_F(Beryl, SymbolMagicStepsInsideANewPair) {
    EXPECT_EQ(type_symbols("", "(@@"), "()L");
    EXPECT_EQ(type_symbols("", "[@@"), "[]L");
    EXPECT_EQ(type_symbols("", "{@@"), "{}L");
    EXPECT_EQ(type_symbols("", "(@@@"), "()L");
}

TEST_F(Beryl, SymbolMagicOnlyStepsRightAfterThePair) {
    EXPECT_EQ(type_symbols("", "()@"), "() {");
    EXPECT_EQ(type_symbols("", "(@;@"), "();;");
}

TEST_F(Beryl, SymbolMagicEndsTheLine) {
    EXPECT_EQ(type_symbols("", "{}@"), "{};");
    EXPECT_EQ(type_symbols("", "[]@"), "[];");
}

// Every pair of symbols, so a swap that is missing or not in the layout is noticed.
TEST_F(Beryl, AdaptiveAfterEverySymbol) {
    const std::map<std::string, char> rules = {
        {"*,", '{'},  {"*{", ','}, {"!(", '{'},  {"!{", '('},   {"(!", '}'},
        {"(}", '!'},  {"'\"", '~'}, {"'~", '"'}, {"\"'", '&'}, {"\"&", '\''},
    };
    const std::string symbols = "~*/$`<>=:!(\").\\_-{}+&#;,|[]'%";
    for (char first : symbols) {
        for (char second : symbols) {
            std::string pair     = {first, second};
            auto        rule     = rules.find(pair);
            std::string expected = {first, rule == rules.end() ? second : rule->second};
            EXPECT_EQ(type_symbols("", pair), expected) << "typed " << pair;
        }
    }
}

// The number layer has some of the same symbols, in other places.
TEST_F(Beryl, OtherLayersAreNotAdapted) {
    const uint8_t numbers = 2;
    KeymapKey     star(numbers, 0, 0, KC_ASTR);
    KeymapKey     comma(numbers, 1, 0, KC_COMM);
    add_key(star);
    add_key(comma);

    idle_for(ADAPTIVE_TERM + 1);
    typed.clear();
    layer_on(numbers);
    is_symbols = true;
    tap_key(star);
    tap_key(comma);
    is_symbols = false;
    layer_off(numbers);

    EXPECT_EQ(typed, "*,");
}

TEST_F(Beryl, AdaptiveSymbolEndsAfterAPause) {
    type_symbols("", "!");
    KeymapKey thumb(0, 4, 3, SPC_SYM);
    thumb.press();
    idle_for(ADAPTIVE_TERM + 1);
    typed.clear();
    is_symbols = true;
    tap_key(symbol_key('('));
    is_symbols = false;
    thumb.release();
    run_one_scan_loop();

    EXPECT_EQ(typed, "(");
}

TEST_F(Beryl, SymbolsAreNotAdapted) {
    EXPECT_EQ(type_symbols("n", ","), ",");
    EXPECT_EQ(type_symbols("n", "."), ".");
}

TEST_F(Beryl, SymbolMagicTypesNothingAfterBackspace) {
    type("n");
    tap_key(KeymapKey(0, 3, 3, KC_BSPC));

    KeymapKey thumb(0, 4, 3, SPC_SYM);
    thumb.press();
    idle_for(TAPPING_TERM + 1);
    typed.clear();
    tap_key(symbol_key('@'));
    thumb.release();
    run_one_scan_loop();

    EXPECT_EQ(typed, "");
}

} // namespace
