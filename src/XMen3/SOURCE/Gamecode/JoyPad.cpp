// JoyPad.cpp -- what the two pads report: which are plugged in, which buttons are held, just pressed or repeating

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

PAD_INFO joypad_data;

/*
================
InitialiseControllers

Starts the pad driver and gives both pads their button layout. The repeat rate and all motors that may be used are set here, too
================
*/
void InitialiseControllers()
{
    int i;
    PAD_CONTROL_DATA *pad_ptr;
    PAD_CONFIG_INFO *config_ptr;                // our name, like that of Read_Joystick

    JoyPad_SystemInitialise();

    pad_ptr = joypad_data.pad;

    for (i = 0; i < 2; i++)
    {
        JoyPad_PadInitialise(i, &pad_ptr->platform);

        pad_ptr->platform.button_enabled = 0xFFFF;
        pad_ptr->platform.analog_enabled = 1;
        pad_ptr->platform.vibration_enabled = 1;
        pad_ptr->repeat_val = 10;

        // Each button gets its own bit: the layout changes nothing
        config_ptr = &joypad_data.pad[i].config;
        config_ptr->up = SCE_PADLup;
        config_ptr->down = SCE_PADLdown;
        config_ptr->left = SCE_PADLleft;
        config_ptr->right = SCE_PADLright;
        config_ptr->triangle_button = SCE_PADRup;
        config_ptr->cross_button = SCE_PADRdown;
        config_ptr->square_button = SCE_PADRleft;
        config_ptr->circle_button = SCE_PADRright;
        config_ptr->l1_button = SCE_PADL1;
        config_ptr->l2_button = SCE_PADL2;
        config_ptr->l3_button = SCE_PADi;
        config_ptr->r1_button = SCE_PADR1;
        config_ptr->r2_button = SCE_PADR2;
        config_ptr->r3_button = SCE_PADj;
        config_ptr->start_button = SCE_PADstart;
        config_ptr->select_button = SCE_PADselect;

        joypad_data.pad[i].vibration_info.shock[0] = 0;
        joypad_data.pad[i].vibration_info.shock[1] = 0;
        joypad_data.pad[i].vibration_info.time = 0;

        pad_ptr++;
    }

    shock_pad = 0;
    active_shock = 0;

    for (i = 0; i < 2; i++)
    {
        active_shock |= 1 << i;
    }

    shock_override = 0;
}

/*
================
Update_Joysticks

Lets the driver read both pads and notes in joypad_data.general.connected which of them answered, one bit for each
================
*/
void Update_Joysticks(int read_type)
{
    PAD_GENERAL_DATA *general_ptr;
    PAD_CONTROL_DATA *pad_ptr;
    int i;

    general_ptr = &joypad_data.general;
    pad_ptr = joypad_data.pad;

    for (i = 0; i < 2; i++)
    {
        if (JoyPad_UpdateInfo(i, &pad_ptr->platform, read_type))
        {
            general_ptr->connected |= 1 << i;
        }
        else
        {
            general_ptr->connected &= ~(1 << i);
        }

        pad_ptr++;
    }
}

/*
================
Read_Joystick

Returns the buttons that are held on a pad and copies the positions of its sticks, and whether it has them and motors. With bit 0 of read_type set they are the bits of the hardware,
otherwise those that the pad's layout has for them
================
*/
int Read_Joystick(int pad, int read_type)
{
    int i;
    int buttons;
    int new_buttons;
    unsigned short *button_ptr;
    PAD_CONFIG_INFO *config_ptr;
    PAD_CONTROL_DATA *pad_ptr;

    pad_ptr = &joypad_data.pad[pad];
    config_ptr = &pad_ptr->config;
    buttons = pad_ptr->platform.button_return;

    pad_ptr->L_Analog_X = pad_ptr->platform.L_Analog_X;
    pad_ptr->L_Analog_Y = pad_ptr->platform.L_Analog_Y;
    pad_ptr->R_Analog_X = pad_ptr->platform.R_Analog_X;
    pad_ptr->R_Analog_Y = pad_ptr->platform.R_Analog_Y;
    pad_ptr->analog_enabled = pad_ptr->platform.analog_enabled;
    pad_ptr->vibration_enabled = pad_ptr->platform.vibration_enabled;

    if (read_type & 1)
    {
        return buttons;
    }

    new_buttons = 0;
    button_ptr = &config_ptr->l2_button;

    // The members of the layout stand in the order of the bits
    for (i = 0; i < 16; i++)
    {
        if (buttons & (1 << i))
        {
            new_buttons |= *button_ptr;
        }

        button_ptr++;
    }

    return new_buttons;
}

/*
================
CheckPadConnection

Is this pad there, or, with -1, any pad at all? Returns 1 also when it has been missing for less than seven calls
================
*/
int CheckPadConnection(int pad)
{
    PAD_GENERAL_DATA *general_ptr;
    PAD_CONTROL_DATA *pad_ptr;

    general_ptr = &joypad_data.general;

    if (pad < 0)
    {
        if (!general_ptr->connected)
        {
            if (++general_ptr->timeout > 6)
            {
                return 0;
            }
        }
        else
        {
            general_ptr->timeout = 0;
        }
    }
    else
    {
        pad_ptr = &joypad_data.pad[pad];

        if ((general_ptr->connected & (1 << pad)) == 0)
        {
            if (++pad_ptr->timeout > 6)
            {
                return 0;
            }
        }
        else
        {
            pad_ptr->timeout = 0;
        }
    }

    return 1;
}

/*
================
UpdatePadInfo

Reads both pads, once per frame. For each pad, and in joypad_data.general for both together: raw are the buttons that are held, debounced those
that weren't held the last time. Only each pad has repeat: those that count as pressed again because they have been held for a while
================
*/
void UpdatePadInfo()
{
    int i;
    int raw;
    int button;
    PAD_GENERAL_DATA *general_ptr;
    PAD_CONTROL_DATA *pad_ptr;

    raw = 0;

    Update_Joysticks(8);

    general_ptr = &joypad_data.general;
    pad_ptr = joypad_data.pad;

    for (i = 0; i < 2; i++)
    {
        button = Read_Joystick(i, 1);

        pad_ptr->debounced = button ^ (pad_ptr->raw & button);
        pad_ptr->raw = button;

        if (pad_ptr->debounced)
        {
            pad_ptr->repeat = pad_ptr->debounced;
            pad_ptr->repeat_timer = pad_ptr->repeat_val;
        }
        else
        {
            if (button)
            {
                if (!pad_ptr->repeat_timer)
                {
                    pad_ptr->repeat = button;
                    pad_ptr->repeat_timer = pad_ptr->repeat_val;
                }
                else
                {
                    pad_ptr->repeat = 0;
                    pad_ptr->repeat_timer--;
                }
            }
            else
            {
                pad_ptr->repeat = 0;
            }
        }

        raw |= button;
        pad_ptr++;
    }

    general_ptr->debounced = raw ^ (general_ptr->raw & raw);
    general_ptr->raw = raw;
}

/*
================
ClearPadInfo

Waits until no button of this pad is held any more
================
*/
void ClearPadInfo(int padNum)
{
    while (joypad_data.pad[padNum].raw)
    {
        UpdatePadInfo();
    }
}

/*
================
SetJoystickRepeatDelayAndRate

Does nothing
================
*/
void SetJoystickRepeatDelayAndRate(int start_delay, int repeat_delay)
{
}

/*
================
ConfigureJoystick

Changes the layout of a pad: the button old_key counts as new_key from now on. Both are bits of SCE_PAD
================
*/
void ConfigureJoystick(unsigned char joy_id, ushort old_key, ushort new_key)
{
    PAD_CONFIG_INFO *config_ptr;    // our name, like that of Read_Joystick

    PX_ASSERT(joy_id < MAX_PLAYERS, 713);

    config_ptr = &joypad_data.pad[joy_id].config;

    switch (old_key)
    {
    case SCE_PADLup:
        config_ptr->up = new_key;
        break;
    case SCE_PADLdown:
        config_ptr->down = new_key;
        break;
    case SCE_PADLleft:
        config_ptr->left = new_key;
        break;
    case SCE_PADLright:
        config_ptr->right = new_key;
        break;
    case SCE_PADRup:
        config_ptr->triangle_button = new_key;
        break;
    case SCE_PADRdown:
        config_ptr->cross_button = new_key;
        break;
    case SCE_PADRleft:
        config_ptr->square_button = new_key;
        break;
    case SCE_PADRright:
        config_ptr->circle_button = new_key;
        break;
    case SCE_PADL1:
        config_ptr->l1_button = new_key;
        break;
    case SCE_PADL2:
        config_ptr->l2_button = new_key;
        break;
    case SCE_PADi:
        config_ptr->l3_button = new_key;
        break;
    case SCE_PADR1:
        config_ptr->r1_button = new_key;
        break;
    case SCE_PADR2:
        config_ptr->r2_button = new_key;
        break;
    case SCE_PADj:
        config_ptr->r3_button = new_key;
        break;
    case SCE_PADstart:
        config_ptr->start_button = new_key;
        break;
    case SCE_PADselect:
        config_ptr->select_button = new_key;
        break;
    default:
        PX_ASSERT(1==0, 772);
        break;
    }
}
