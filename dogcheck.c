#include <stdio.h>
#include <malloc.h>

#include <gsKit.h>
#include <dmaKit.h>
#include <gsToolkit.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <audsrv.h>
#include <sbv_patches.h>

#include "dogdance_1.c"
#include "dogdance_2.c"
#include "dogdance_mus.c"
#include "aud_drv.c"

u32 dogclut[256] __attribute__((aligned(16))) = {
	[0]   = 0x80000000,
	[255] = 0x80FFFFFF,
};

void wait_n_frames(GSGLOBAL *gsGlobal, int n) {
	for (int i = 0; i < n; i++) {
		gsKit_sync_flip(gsGlobal);
	}
}

int main(int argc, char *argv[]) {
	GSGLOBAL *gsGlobal;
	GSTEXTURE Dog1, Dog2;

	extern unsigned char dogdance1[];
	extern unsigned char dogdance2[];

	gsGlobal = gsKit_init_global();

	gsGlobal->ZBuffering = GS_SETTING_OFF;
	gsGlobal->DoubleBuffering = GS_SETTING_OFF;	// This disables the spawn of satan

	dmaKit_init(D_CTRL_RELE_OFF, D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC, D_CTRL_STD_OFF, D_CTRL_RCYC_8, 1 << DMA_CHANNEL_GIF);
	dmaKit_chan_init(DMA_CHANNEL_GIF);

	gsKit_init_screen(gsGlobal);
	gsKit_mode_switch(gsGlobal, GS_ONESHOT);
	gsKit_clear(gsGlobal, GS_SETREG_RGBAQ(0x00,0x00,0x00,0x00,0x00));

	// Assorted texture initialization
	Dog1.Height = 480;
	Dog2.Height = 480;
	Dog1.Width = 640;
	Dog2.Width = 640;
	Dog1.PSM = GS_PSM_T8;
	Dog2.PSM = GS_PSM_T8;
	Dog1.Mem = (void *)dogdance1;
	Dog2.Mem = (void *)dogdance2;
	Dog1.Vram = gsKit_vram_alloc(gsGlobal, gsKit_texture_size(Dog1.Width, Dog1.Height, Dog1.PSM), GSKIT_ALLOC_USERBUFFER);
	Dog2.Vram = gsKit_vram_alloc(gsGlobal, gsKit_texture_size(Dog2.Width, Dog2.Height, Dog2.PSM), GSKIT_ALLOC_USERBUFFER);
	Dog1.Clut = dogclut;
	Dog2.Clut = dogclut;
	Dog1.ClutPSM = GS_PSM_CT32;
	Dog2.ClutPSM = GS_PSM_CT32;
	Dog1.VramClut = gsKit_vram_alloc(gsGlobal, gsKit_texture_size(16, 16, GS_PSM_CT32), GSKIT_ALLOC_USERBUFFER);
	Dog2.VramClut = gsKit_vram_alloc(gsGlobal, gsKit_texture_size(16, 16, GS_PSM_CT32), GSKIT_ALLOC_USERBUFFER);
	Dog1.Filter = GS_FILTER_NEAREST;
	Dog2.Filter = GS_FILTER_NEAREST;
	gsKit_texture_upload(gsGlobal, &Dog1);
	gsKit_texture_upload(gsGlobal, &Dog2);

	// Everything related to audio
	extern unsigned char audsrv_irx[];
	extern unsigned int size_audsrv_irx;
	extern unsigned char dogdance_mus[];
	audsrv_adpcm_t sample;
	extern unsigned int size_dogdance_mus;
	u8* buffer;

	sceSifInitRpc(0);
	sbv_patch_enable_lmb();
	SifLoadModule("rom0:LIBSD", 0, NULL);
	SifExecModuleBuffer((void *)audsrv_irx, size_audsrv_irx, 0, NULL, NULL);
	audsrv_init();

	buffer = (void *)dogdance_mus;

	audsrv_adpcm_init();
        audsrv_set_volume(MAX_VOLUME);
        audsrv_load_adpcm(&sample, buffer, size_dogdance_mus);
        int channel = audsrv_ch_play_adpcm(-1, &sample);
        audsrv_adpcm_set_volume_and_pan(channel, MAX_VOLUME, 0);

	while(1) {
		gsKit_prim_sprite_texture(gsGlobal, &Dog1, 	0.0f,  // X1
                	                                        0.0f,  // Y1
                        	                                0.0f,  // U1
                                	                        0.0f,  // V1
                                        	                Dog1.Width, // X2
                                                	        Dog1.Height, // Y2
                                                        	Dog1.Width, // U2
                                                        	Dog1.Height, // V2
                                                        	3,
						GS_SETREG_RGBAQ(0x80,0x80,0x80,0x80,0x00));
		gsKit_queue_exec(gsGlobal);
                wait_n_frames(gsGlobal, 15);
		gsKit_prim_sprite_texture(gsGlobal, &Dog2, 	0.0f,  // X1
                	                                        0.0f,  // Y1
                        	                                0.0f,  // U1
                                	                        0.0f,  // V1
                                        	                Dog2.Width, // X2
                                                	        Dog2.Height, // Y2
                                                        	Dog2.Width, // U2
                                                        	Dog2.Height, // V2
                                                        	3,
						GS_SETREG_RGBAQ(0x80,0x80,0x80,0x80,0x00));
                gsKit_queue_exec(gsGlobal);
		wait_n_frames(gsGlobal, 15);
	}

	return 0;
}
