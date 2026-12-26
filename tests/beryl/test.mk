KEYMAP_DIR := $(abspath $(TEST_PATH)/../../keyboards/ferris/sweep/keymaps/jasmine)

# The tests run the real source file
SRC += $(KEYMAP_DIR)/beryl.c

# Firmware builds set this to the header of the keyboard
OPT_DEFS += -DQMK_KEYBOARD_H=\"quantum.h\"

# On in the firmware too, beryl.c needs the keycode it adds to key records
COMBO_ENABLE = yes

INTROSPECTION_KEYMAP_C = test_keymap.c
