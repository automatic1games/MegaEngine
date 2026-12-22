#pragma once

#include "SDL3/SDL.h"

namespace Mega {
    enum KeyCode
    {
        MK_KEY_UNKNOWN = 0,
        MK_KEY_A = SDL_SCANCODE_A,
        MK_KEY_B = SDL_SCANCODE_B,
        MK_KEY_C = SDL_SCANCODE_C,
        MK_KEY_D = SDL_SCANCODE_D,
        MK_KEY_E = SDL_SCANCODE_E,
        MK_KEY_F = SDL_SCANCODE_F,
        MK_KEY_G = SDL_SCANCODE_G,
        MK_KEY_H = SDL_SCANCODE_H,
        MK_KEY_I = SDL_SCANCODE_I,
        MK_KEY_J = SDL_SCANCODE_J,
        MK_KEY_K = SDL_SCANCODE_K,
        MK_KEY_L = SDL_SCANCODE_L,
        MK_KEY_M = SDL_SCANCODE_M,
        MK_KEY_N = SDL_SCANCODE_N,
        MK_KEY_O = SDL_SCANCODE_O,
        MK_KEY_P = SDL_SCANCODE_P,
        MK_KEY_Q = SDL_SCANCODE_Q,
        MK_KEY_R = SDL_SCANCODE_R,
        MK_KEY_S = SDL_SCANCODE_S,
        MK_KEY_T = SDL_SCANCODE_T,
        MK_KEY_U = SDL_SCANCODE_U,
        MK_KEY_V = SDL_SCANCODE_V,
        MK_KEY_W = SDL_SCANCODE_W,
        MK_KEY_X = SDL_SCANCODE_X,
        MK_KEY_Y = SDL_SCANCODE_Y,
        MK_KEY_Z = SDL_SCANCODE_Z,

        // Numbers
        MK_KEY_1 = SDL_SCANCODE_1,
        MK_KEY_2 = SDL_SCANCODE_2,
        MK_KEY_3 = SDL_SCANCODE_3,
        MK_KEY_4 = SDL_SCANCODE_4,
        MK_KEY_5 = SDL_SCANCODE_5,
        MK_KEY_6 = SDL_SCANCODE_6,
        MK_KEY_7 = SDL_SCANCODE_7,
        MK_KEY_8 = SDL_SCANCODE_8,
        MK_KEY_9 = SDL_SCANCODE_9,
        MK_KEY_0 = SDL_SCANCODE_0,

        // Function keys
        MK_KEY_F1 = SDL_SCANCODE_F1,
        MK_KEY_F2 = SDL_SCANCODE_F2,
        MK_KEY_F3 = SDL_SCANCODE_F3,
        MK_KEY_F4 = SDL_SCANCODE_F4,
        MK_KEY_F5 = SDL_SCANCODE_F5,
        MK_KEY_F6 = SDL_SCANCODE_F6,
        MK_KEY_F7 = SDL_SCANCODE_F7,
        MK_KEY_F8 = SDL_SCANCODE_F8,
        MK_KEY_F9 = SDL_SCANCODE_F9,
        MK_KEY_F10 = SDL_SCANCODE_F10,
        MK_KEY_F11 = SDL_SCANCODE_F11,
        MK_KEY_F12 = SDL_SCANCODE_F12,

        MK_KEY_ESCAPE = SDL_SCANCODE_ESCAPE,
        MK_KEY_DELETE = SDL_SCANCODE_DELETE,
        MK_KEY_RETURN = SDL_SCANCODE_RETURN,
        MK_KEY_BACKSPACE = SDL_SCANCODE_BACKSPACE,
        MK_KEY_TAB = SDL_SCANCODE_TAB,
        MK_KEY_SPACE = SDL_SCANCODE_SPACE,
        MK_KEY_MINUS = SDL_SCANCODE_MINUS,
        MK_KEY_EQUALS = SDL_SCANCODE_EQUALS,
        MK_KEY_LEFTBRACKET = SDL_SCANCODE_LEFTBRACKET,
        MK_KEY_RIGHTBRACKET = SDL_SCANCODE_RIGHTBRACKET,
        MK_KEY_BACKSLASH = SDL_SCANCODE_BACKSLASH,
        MK_KEY_SEMICOLON = SDL_SCANCODE_SEMICOLON,
        MK_KEY_APOSTROPHE = SDL_SCANCODE_APOSTROPHE,
        MK_KEY_COMMA = SDL_SCANCODE_COMMA,
        MK_KEY_PERIOD = SDL_SCANCODE_PERIOD,
        MK_KEY_SLASH = SDL_SCANCODE_SLASH,
        MK_KEY_CAPSLOCK = SDL_SCANCODE_CAPSLOCK,
        MK_KEY_LSHIFT = SDL_SCANCODE_LSHIFT,
        MK_KEY_LCTRL = SDL_SCANCODE_LCTRL,
        MK_KEY_LALT = SDL_SCANCODE_LALT,
        MK_KEY_RSHIFT = SDL_SCANCODE_RSHIFT,
        MK_KEY_RCTRL = SDL_SCANCODE_RCTRL,
        MK_KEY_RALT = SDL_SCANCODE_RALT,
        MK_KEY_ENTER = SDL_SCANCODE_KP_ENTER,

		//Arrow keys
		MK_KEY_ARROW_UP = SDL_SCANCODE_UP,
		MK_KEY_ARROW_DOWN = SDL_SCANCODE_DOWN,
		MK_KEY_ARROW_LEFT = SDL_SCANCODE_LEFT,
		MK_KEY_ARROW_RIGHT = SDL_SCANCODE_RIGHT
	};

    inline static KeyCode SDLKeyCodeToFirebox(SDL_Keycode sdlKeyCode)
    {
        switch (sdlKeyCode)
        {
        case SDLK_A: return MK_KEY_A;
        case SDLK_B: return MK_KEY_B;
        case SDLK_C: return MK_KEY_C;
        case SDLK_D: return MK_KEY_D;
        case SDLK_E: return MK_KEY_E;
        case SDLK_F: return MK_KEY_F;
        case SDLK_G: return MK_KEY_G;
        case SDLK_H: return MK_KEY_H;
        case SDLK_I: return MK_KEY_I;
        case SDLK_J: return MK_KEY_J;
        case SDLK_K: return MK_KEY_K;
        case SDLK_L: return MK_KEY_L;
        case SDLK_M: return MK_KEY_M;
        case SDLK_N: return MK_KEY_N;
        case SDLK_O: return MK_KEY_O;
        case SDLK_P: return MK_KEY_P;
        case SDLK_Q: return MK_KEY_Q;
        case SDLK_R: return MK_KEY_R;
        case SDLK_S: return MK_KEY_S;
        case SDLK_T: return MK_KEY_T;
        case SDLK_U: return MK_KEY_U;
        case SDLK_V: return MK_KEY_V;
        case SDLK_W: return MK_KEY_W;
        case SDLK_X: return MK_KEY_X;
        case SDLK_Y: return MK_KEY_Y;
        case SDLK_Z: return MK_KEY_Z;
        case SDLK_1: return MK_KEY_1;
        case SDLK_2: return MK_KEY_2;
        case SDLK_3: return MK_KEY_3;
        case SDLK_4: return MK_KEY_4;
        case SDLK_5: return MK_KEY_5;
        case SDLK_6: return MK_KEY_6;
        case SDLK_7: return MK_KEY_7;
        case SDLK_8: return MK_KEY_8;
        case SDLK_9: return MK_KEY_9;
        case SDLK_0: return MK_KEY_0;
        case SDLK_F1: return MK_KEY_F1;
        case SDLK_F2: return MK_KEY_F2;
        case SDLK_F3: return MK_KEY_F3;
        case SDLK_F4: return MK_KEY_F4;
        case SDLK_F5: return MK_KEY_F5;
        case SDLK_F6: return MK_KEY_F6;
        case SDLK_F7: return MK_KEY_F7;
        case SDLK_F8: return MK_KEY_F8;
        case SDLK_F9: return MK_KEY_F9;
        case SDLK_F10: return MK_KEY_F10;
        case SDLK_F11: return MK_KEY_F11;
        case SDLK_F12: return MK_KEY_F12;
        case SDLK_ESCAPE: return MK_KEY_ESCAPE;
        case SDLK_DELETE: return MK_KEY_DELETE;
        case SDLK_RETURN: return MK_KEY_RETURN;
        case SDLK_BACKSPACE: return MK_KEY_BACKSPACE;
        case SDLK_TAB: return MK_KEY_TAB;
        case SDLK_SPACE: return MK_KEY_SPACE;
        case SDLK_MINUS: return MK_KEY_MINUS;
        case SDLK_EQUALS: return MK_KEY_EQUALS;
        case SDLK_LEFTBRACKET: return MK_KEY_LEFTBRACKET;
        case SDLK_RIGHTBRACKET: return MK_KEY_RIGHTBRACKET;
        case SDLK_BACKSLASH: return MK_KEY_BACKSLASH;
		}
	}

    inline static SDL_Keycode FireboxKeyCodeToSDL(KeyCode keyCode)
    {
        switch (keyCode)
        {
        case MK_KEY_A: return SDLK_A;
        case MK_KEY_B: return SDLK_B;
        case MK_KEY_C: return SDLK_C;
        case MK_KEY_D: return SDLK_D;
        case MK_KEY_E: return SDLK_E;
        case MK_KEY_F: return SDLK_F;
        case MK_KEY_G: return SDLK_G;
        case MK_KEY_H: return SDLK_H;
        case MK_KEY_I: return SDLK_I;
        case MK_KEY_J: return SDLK_J;
        case MK_KEY_K: return SDLK_K;
        case MK_KEY_L: return SDLK_L;
        case MK_KEY_M: return SDLK_M;
        case MK_KEY_N: return SDLK_N;
        case MK_KEY_O: return SDLK_O;
        case MK_KEY_P: return SDLK_P;
        case MK_KEY_Q: return SDLK_Q;
        case MK_KEY_R: return SDLK_R;
        case MK_KEY_S: return SDLK_S;
        case MK_KEY_T: return SDLK_T;
        case MK_KEY_U: return SDLK_U;
        case MK_KEY_V: return SDLK_V;
        case MK_KEY_W: return SDLK_W;
        case MK_KEY_X: return SDLK_X;
        case MK_KEY_Y: return SDLK_Y;
        case MK_KEY_Z: return SDLK_Z;
        case MK_KEY_1: return SDLK_1;
        case MK_KEY_2: return SDLK_2;
        case MK_KEY_3: return SDLK_3;
        case MK_KEY_4: return SDLK_4;
        case MK_KEY_5: return SDLK_5;
        case MK_KEY_6: return SDLK_6;
        case MK_KEY_7: return SDLK_7;
        case MK_KEY_8: return SDLK_8;
        case MK_KEY_9: return SDLK_9;
        case MK_KEY_0: return SDLK_0;
        case MK_KEY_F1: return SDLK_F1;
        case MK_KEY_F2: return SDLK_F2;
        case MK_KEY_F3: return SDLK_F3;
        case MK_KEY_F4: return SDLK_F4;
        case MK_KEY_F5: return SDLK_F5;
        case MK_KEY_F6: return SDLK_F6;
        case MK_KEY_F7: return SDLK_F7;
        case MK_KEY_F8: return SDLK_F8;
        case MK_KEY_F9: return SDLK_F9;
        case MK_KEY_F10: return SDLK_F10;
        case MK_KEY_F11: return SDLK_F11;
        case MK_KEY_F12: return SDLK_F12;
        case MK_KEY_ESCAPE: return SDLK_ESCAPE;
        case MK_KEY_DELETE: return SDLK_DELETE;
        case MK_KEY_RETURN: return SDLK_RETURN;
        case MK_KEY_BACKSPACE: return SDLK_BACKSPACE;
        case MK_KEY_TAB: return SDLK_TAB;
        case MK_KEY_SPACE: return SDLK_SPACE;
        case MK_KEY_MINUS: return SDLK_MINUS;
        case MK_KEY_EQUALS: return SDLK_EQUALS;
        case MK_KEY_LEFTBRACKET: return SDLK_LEFTBRACKET;
        case MK_KEY_RIGHTBRACKET: return SDLK_RIGHTBRACKET;
        case MK_KEY_BACKSLASH: return SDLK_BACKSLASH;
        }
    }
}