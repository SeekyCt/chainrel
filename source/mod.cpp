#include <common.h>
#include <spm/fontmgr.h>
#include <spm/spmario.h>
#include <spm/wpadmgr.h>
#include <wii/dvd.h>
#include <wii/ipc.h>
#include <wii/vi.h>
#include <wii/DEMOInit.h>
#include <wii/wpad.h>
#include <msl/string.h>

#include "chainloader.h"
#include "mod.h"
#include "patch.h"

namespace chainrel {

/*
    Entrypoint
*/

void drawString(const char * str, f32 x, f32 y, const wii::gx::GXColor * colour, f32 scale)
{
    // Handle colour so alpha is ready for draw start
    wii::gx::GXColor _colour = *colour;

    // Initialise
	spm::fontmgr::FontDrawStart_alpha(_colour.a);

    // Handle settings
	spm::fontmgr::FontDrawScale(scale);

    _colour.a = 0xff; // Alpha doesn't work here, so override it to max
    spm::fontmgr::FontDrawColor(&_colour);

    spm::fontmgr::FontDrawEdgeOff();
    spm::fontmgr::FontDrawNoiseOff();    
    spm::fontmgr::FontDrawRainbowColor();
    spm::fontmgr::FontDrawRainbowColorOff();

    // Draw
    spm::fontmgr::FontDrawString(x, y, str);	
}

static const wii::gx::GXColor white {0xff, 0xff, 0xff, 0xff};
static const wii::gx::GXColor red {0xff, 0x20, 0x20, 0xff};
static const wii::gx::GXColor blue {0x40, 0x40, 0xff, 0xff};

static const f32 screenTop = 228.0f;
static const f32 screenBottom = -228.0f;

static const f32 scale = 0.8f;
static const f32 lineHeight = 18.0f * scale;

static const f32 titleY = 195.0f;
static const f32 bodyTop = titleY - (lineHeight * 2);
static const f32 bodyBottom = screenBottom - lineHeight;
static const f32 bodyLeft = -250.0f;


void main()
{
    wii::os::OSReport(MOD_VERSION": main running\n");


    while ((spm::wpadmgr::wpadGetButtonsPressed(0) & (WPAD_BTN_2|WPAD_BTN_A)) == 0)
    {
        // Check if power button was pressed
        if (spm::spmario::spmario_doShutdown)
        {
            wii::vi::VISetBlack(1);
            wii::vi::VIFlush();
            wii::vi::VIWaitForRetrace();
            wii::vi::VIWaitForRetrace();
            wii::vi::VIWaitForRetrace();
            wii::os::OSShutdownSystem();
            while (true) {};
        }

        // Start frame
        wii::mtx::Mtx44 mtx;
        wii::DEMOInit::DEMOBeforeRender();
        wii::mtx::C_MTXOrtho(mtx, screenTop, screenBottom, -304.0f, 304.0f, scale, 1000.0f);
        wii::gx::GXSetProjection(mtx, wii::gx::GX_ORTHOGRAPHIC);

        drawString("Rel Mod Chainloader", bodyLeft, titleY, &blue, scale);

        for (int i = 0; i < 10; i++)
            drawString("test string", bodyLeft, bodyTop - (lineHeight * i), &white, scale);

        // End frame
        wii::DEMOInit::DEMODoneRender();

        spm::wpadmgr::wpadMain();
    }
}

}
