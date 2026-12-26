// JoyPadDrv.cpp -- the pads: finds out what they can do, reads them, and drives their motors

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../Paradox/PxDebug.h"

int actuator_init[] = { 0 };
unsigned char align[] = { 0, 1, 255, 255, 255, 255 };
int shock_override;
int active_shock;
int shock_pad;
ACTUATORDEF actuator_info[2];

/*
================
JoyPad_SystemInitialise
================
*/
void JoyPad_SystemInitialise()
{
    scePadInit(0);
}

/*
================
JoyPad_PadInitialise

Opens the port of a pad. Its own data go into memory that stays, on an address that is a multiple of 64 as Sony's library wants
================
*/
void JoyPad_PadInitialise(int pad, PLATFORM_PAD_DEF *ptr)
{
    char *temp_ptr;
    PS2PADINFO *info_ptr;    // our name; JoyPad_UpdateInfo has it

    temp_ptr = MEMORY_ALLOC(PROTECTED_LOW_MEM, sizeof(PS2PADINFO), 143);
    info_ptr = (PS2PADINFO *) temp_ptr;

    ptr->machine_data = info_ptr;

    info_ptr->port = pad;
    info_ptr->slot = 0;
    info_ptr->state = 0;

    scePadPortOpen(info_ptr->port, info_ptr->slot, info_ptr->buffer);
}

/*
================
Process_Joystick

Hands on what was read: the buttons, of which only the enabled ones count, and the two sticks. The pad gives a 0 for a button that is pressed
================
*/
void Process_Joystick(int index, PLATFORM_PAD_DEF *ptr, int read_type)
{
    PADDEF *pad;
    PS2PADINFO *machine;
    unsigned short buttons;    // our name

    machine = (PS2PADINFO *) ptr->machine_data;
    pad = &machine->input;

    buttons = ~((pad->buttonsH << 8) | pad->buttonsL);
    buttons &= ptr->button_enabled;
    ptr->button_return = buttons;

    ptr->L_Analog_X = pad->LanalogueLR;
    ptr->L_Analog_Y = pad->LanalogueUD;
    ptr->R_Analog_X = pad->RanalogueLR;
    ptr->R_Analog_Y = pad->RanalogueUD;
}

/*
================
JoyPad_UpdateInfo

Once in each frame: brings a new pad step by step into its best mode, then reads it. Returns 1 if it was read; without that nothing is pressed and
the sticks are in the middle. info_ptr->state: 0 a new pad, 40 to 42 a digital one that is asked to change to its analogue mode, 70 to 77 a
DUALSHOCK 2 that is asked for the pressure of its buttons, 99 ready
================
*/
int JoyPad_UpdateInfo(int pad, PLATFORM_PAD_DEF *ptr, int type)
{
    int id;
    int val;
    int exid;
    int flag;
    int state;
    PS2PADINFO *info_ptr;

    flag = 0;

    info_ptr = (PS2PADINFO *) ptr->machine_data;

    state = scePadGetState(info_ptr->port, info_ptr->slot);
    if (state == scePadStateDiscon)
    {
        info_ptr->state = 0;
    }

    switch (info_ptr->state)
    {
    case 0:
        if (state != scePadStateStable && state != scePadStateFindCTP1)
        {
            break;
        }

        id = scePadInfoMode(info_ptr->port, info_ptr->slot, InfoModeCurID, 0);
        if (id == 0)
        {
            break;
        }

        exid = scePadInfoMode(info_ptr->port, info_ptr->slot, InfoModeCurExID, 0);
        if (exid > 0)
        {
            id = exid;
            shock_pad |= 1 << info_ptr->port;
            ptr->vibration_enabled = 1;
        }
        else
        {
            ptr->vibration_enabled = 0;
        }

        switch (id)
        {
        case 4:
            info_ptr->state = 40;
            ptr->analog_enabled = 0;
            break;
        case 7:
            info_ptr->state = 70;
            ptr->analog_enabled = 1;
            break;
        default:
            info_ptr->state = 99;
            ptr->analog_enabled = 0;
            break;
        }
        break;
    case 40:
        // is there more than one mode?
        val = scePadInfoMode(info_ptr->port, info_ptr->slot, InfoModeIdTable, -1);
        if (val == 0)
        {
            info_ptr->state = 99;
        }
        else
        {
            info_ptr->state++;
        }
        break;
    case 41:
        val = scePadSetMainMode(info_ptr->port, info_ptr->slot, 1, 3);
        if (val == 1)
        {
            info_ptr->state++;
        }
        break;
    case 42:
        val = scePadGetReqState(info_ptr->port, info_ptr->slot);
        if (val == scePadReqStateFaild)
        {
            info_ptr->state--;
        }
        else if (val == scePadReqStateComplete)
        {
            info_ptr->state = 0;
        }
        break;
    case 70:
        val = scePadInfoPressMode(info_ptr->port, info_ptr->slot);
        if (val == 1)
        {
            info_ptr->state = 76;
        }
        else
        {
            info_ptr->state = 99;
        }
        break;
    case 76:
        val = scePadEnterPressMode(info_ptr->port, info_ptr->slot);
        if (val == 1)
        {
            info_ptr->state++;
        }
        break;
    case 77:
        val = scePadGetReqState(info_ptr->port, info_ptr->slot);
        if (val == scePadReqStateFaild)
        {
            info_ptr->state--;
        }
        else if (val == scePadReqStateComplete)
        {
            info_ptr->state = 99;
        }
        break;
    default:
        if (state == scePadStateStable || state == scePadStateFindCTP1)
        {
            scePadRead(info_ptr->port, info_ptr->slot, &info_ptr->input.empty);
            Process_Joystick(pad, ptr, type);
            flag = 1;
        }
        break;
    }

    if (!flag)
    {
        ptr->button_return = 0;
        ptr->L_Analog_X = 128;
        ptr->L_Analog_Y = 128;
        ptr->R_Analog_X = 128;
        ptr->R_Analog_Y = 128;
    }

    return flag;
}

/*
================
OutputShockData

Sends the strength of its two motors to a pad. The first time it tells the pad which byte is for which motor
================
*/
void OutputShockData(int index)
{
    int port = index;
    int status;

    if (scePadInfoMode(port, 0, InfoModeCurExID, 0) != 0)
    {
        status = scePadGetState(port, 0);

        if (status == 1)
        {
            actuator_init[port] = 0;
        }

        if (actuator_init[port] == 0)
        {
            if (status == scePadStateFindCTP1)
            {
                actuator_init[port] = 1;
            }
            else if (status == scePadStateStable)
            {
                if (scePadSetActAlign(port, 0, align) != 0)
                {
                    actuator_init[port] = 1;
                }
            }
        }
        else
        {
            scePadSetActDirect(port, 0, actuator_info[port].shock);
        }
    }
}

/*
================
JoyPad_SetShockValue

Lets a pad shake for time frames. value1 is for the small motor, value2 for the large one, and a negative value leaves its motor as it is
================
*/
void JoyPad_SetShockValue(int index, int value1, int value2, int time)
{
    if (joypad_data.pad[index].vibration_enabled && (active_shock >> index) & 1)
    {
        if (value1 >= 0)
        {
            actuator_info[index].shock[0] = value1;
        }

        if (value2 >= 0)
        {
            if (!shock_override)
            {
                actuator_info[index].shock[0] = 1;
            }
            else
            {
                actuator_info[index].shock[1] = value2;
            }
        }

        actuator_info[index].time = time;
    }
}

/*
================
JoyPad_UpdateShockValues

Once in each frame: counts the time down, and stops the motors at its end
================
*/
void JoyPad_UpdateShockValues()
{
    int i;

    for (i = 0; i < 2; i++)
    {
        if (joypad_data.pad[i].vibration_enabled && (active_shock >> i) & 1)
        {
            if (actuator_info[i].time)
            {
                actuator_info[i].time--;
            }
            else
            {
                actuator_info[i].shock[0] = 0;
                actuator_info[i].shock[1] = 0;
            }

            OutputShockData(i);
        }
    }
}

/*
================
JoyPad_StopAllShocks

Stops the motors of both pads
================
*/
void JoyPad_StopAllShocks()
{
    int i;

    for (i = 0; i < 2; i++)
    {
        if (joypad_data.pad[i].vibration_enabled && (active_shock >> i) & 1)
        {
            actuator_info[i].shock[0] = 0;
            actuator_info[i].shock[1] = 0;

            OutputShockData(i);
        }
    }
}
