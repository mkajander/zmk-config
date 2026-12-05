#define VIAL_KEYBOARD_UID {0x4F, 0x2D, 0x5A, 0x8A, 0x49, 0x7C, 0xDF, 0x1D}

#define VIAL_UNLOCK_COMBO_ROWS {0, 5}
#define VIAL_UNLOCK_COMBO_COLS {0, 0}

// Per-layer lighting (layer_lights.c) sends the lit keys to the other half.
#define SPLIT_TRANSACTION_IDS_USER RPC_ID_USER_LAYER_LIGHTS

// The firmware that came on the board limits brightness to 50. Keebart's
// newer source allows 100. Keep 50, so that the lighting is as bright as
// before and draws the same current at the same slider position.
#undef RGB_MATRIX_MAXIMUM_BRIGHTNESS
#define RGB_MATRIX_MAXIMUM_BRIGHTNESS 50
