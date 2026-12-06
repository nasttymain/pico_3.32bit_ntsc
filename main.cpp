//#define VIDEO_TEST_PTN_COLOR

#include <stdio.h>
#include <cvbs.hpp>
#include <cvbs_extras/cvbs_dimz.hpp>
#include <cvbs_extras/cvbs_sprite.hpp>
#include <cvbs_extras/picopico_sound/picopico.hpp>
#include "pico/time.h"

#include "video_util/fps.hpp"


#include "example_or_test/color_grayscale_test.hpp"

uint8_t mode = 0;
int modeframe = 0;
constexpr const uint8_t maxmodes = 6;
void next_mode(){
    mode = (mode + 1) % maxmodes;
    modeframe = -1;
}
uint8_t modeskip[maxmodes] = {0, 0, 0, 1, 1, 0};

constexpr const uint8_t test_ei[384] = {0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 2, 2, 2, 2, 2, 2, 1, 1, 0, 0, 0, 0, 0, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 0, 0, 0, 1, 2, 2, 2, 1, 2, 2, 2, 2, 1, 2, 2, 2, 1, 0, 0, 1, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 1, 0, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 1, 2, 2, 1, 1, 2, 2, 1, 2, 2, 2, 1, 1, 2, 2, 2, 2, 1, 1, 2, 2, 1, 1, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 2, 2, 2, 3, 3, 2, 2, 3, 3, 2, 2, 2, 1, 1, 0, 1, 2, 2, 3, 2, 2, 2, 2, 2, 2, 3, 2, 2, 1, 0, 0, 1, 2, 2, 2, 3, 3, 2, 2, 3, 3, 2, 2, 2, 1, 0, 0, 0, 1, 2, 3, 2, 2, 2, 2, 2, 2, 3, 2, 1, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 2, 2, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0};

cvbssprite::sprite sprite_ei;

void draw_by_core1();

void frame_pointer();
void frame_f_counter();
void frame_demo0();
void frame_demo1();
void frame_demo2();
void frame_demo3();
void frame_demo4();
void frame_demo5();
constexpr uint32_t DEMO5_COUNT = 1024;
float   demo5_x [DEMO5_COUNT];
float   demo5_y [DEMO5_COUNT];
float   demo5_xs[DEMO5_COUNT];
float   demo5_ys[DEMO5_COUNT];
uint8_t demo5_c [DEMO5_COUNT];

int main() {
    
    init_video_on_core1();
    setDisplayMode(SCREEN_FULLWIDTH_COLOR);
    set_flip_mode(0);

    
    //picopico_all_init();

    sprite_ei.pattern = test_ei;
    sprite_ei.palette[0] = COLOR_TRANSPARENT;
    sprite_ei.palette[1] = COLOR_BLACK;
    sprite_ei.palette[2] = COLOR_WHITE;
    sprite_ei.palette[3] = COLOR_LIGHTGRAY;
    sprite_ei.xpos = 48;
    sprite_ei.ypos = 80;
    sprite_ei.xsize = 16;
    sprite_ei.ysize = 24;

    
    stdio_init_all();

    core1_loop = &draw_by_core1;

    while(1){
        sleep_ms(1);
    }
}

uint f = 0;
float mx = DISP_RES_X / 4;
float my = DISP_RES_Y / 2;

void draw_by_core1(){
    while(1){
        
        if      (mode == 0){
            if(modeskip[mode] != 0){
                next_mode();
            }else{
                frame_demo0();
            }
        }else if(mode == 1){
            if(modeskip[mode] != 0){
                next_mode();
            }else{
                frame_demo1();
            }
        }else if(mode == 2){
            if(modeskip[mode] != 0){
                next_mode();
            }else{
                frame_demo2();
            }
        }else if(mode == 3){
            if(modeskip[mode] != 0){
                next_mode();
            }else{
                frame_demo3();
            }
        }else if(mode == 4){
            if(modeskip[mode] != 0){
                next_mode();
            }else{
                frame_demo4();
            }
        }else if(mode == 5){
            if(modeskip[mode] != 0){
                next_mode();
            }else{
                frame_demo5();
            }
        }else{
            // invalid mode
            next_mode();
        }
        
        // general
        font("", 8);
        palcolor(COLOR_BLACK);
        frame_f_counter();
        frame_pointer();
        fps::draw_fps();
        
        wait_for_vsync();
        do_flip();
        f += 1;
        modeframe += 1;
    }
}


void frame_pointer(){
    mx += sinf((float)(f % 720) / 360 * M_PI);
    my += cosf((float)(f % 720) / 360 * M_PI);
    video_pointer_set((int16_t)mx, (int16_t)my);
}

void frame_f_counter(){
    palcolor(COLOR_WHITE);
    boxf(0, 0, DISP_RES_X, 24);
    palcolor(COLOR_BLACK);
    box (0, 0, DISP_RES_X, 24);
    pos(16, 16);
    char s[40];
    snprintf(s, sizeof(s), "modeframe %u", modeframe);
    mes(s);
    pos(192, 16);
    snprintf(s, sizeof(s), "mode %u", mode);
    mes(s);
}

void frame_demo0(){
    if(modeframe == 0){
        set_flip_mode(0);
        setDisplayMode(SCREEN_FULLWIDTH_COLOR);
        clrgraph(1);
        
        palcolor(COLOR_BLACK);
        font("", 8);
        pos((DISP_RES_X -  4 * 8) / 2, (DISP_RES_Y - 8) / 2);
        mes("/\\\\/");
        pos((DISP_RES_X -  4 * 8) / 2 + 1, (DISP_RES_Y - 8) / 2);
        mes("/\\\\/");
        pos((DISP_RES_X - 14 * 8) / 2, (DISP_RES_Y + 8) / 2);
        mes("(C)2026 nastty");
    }
    
    if(modeframe >= 300){
        next_mode();
    }
}

void frame_demo1(){
    if(modeframe == 0){
        set_flip_mode(0);
        setDisplayMode(SCREEN_FULLWIDTH_COLOR);
        clrgraph(1);
        
        font("", 8);
        c_g_test::draw();
        sprite_ei.draw();
        palcolor(COLOR_BLACK);
        pos(16, 32);
        font("", 8);
        mes("Hello, World! こんにちは世界!!コンニチハ!!\nEI DAYO!");
        palcolor(COLOR_LIGHTGRAY);
        box(16, 32, 16 + ginfo_mesx, 32 + ginfo_mesy);
        char s[40];
        snprintf(s, sizeof(s), "ginfo_mesx: %d ginfo_mesy: %d\n", ginfo_mesx, ginfo_mesy);
        palcolor(COLOR_BLACK);
        mes(s);    
    }
    
    if(modeframe == 300){
        setDisplayMode(SCREEN_GRAYSCALE);
    }
    
    if(modeframe >= 600){
        next_mode();
    }
}


void frame_demo2(){
    if(modeframe == 0){
        set_flip_mode(0);
        setDisplayMode(SCREEN_FULLWIDTH_COLOR);
        clrgraph(1);
        
        palcolor(COLOR_BLACK);
        pos(0, 48);
        font("", 8);
        mes("FONTS TEST.");
        
        pos(0, 64);
        for(uint fs = 8; fs < 40; fs += 8){
            font("", fs);
            mes("Hello, World! こんにちは世界!!コンニチハ!!");
        }

        font("", 8);
        mes("");
        
        const uint _y = ginfo_cy;
        
        palcolor(COLOR_RED);
        mes("Hello, World! こんにちは世界!");
        palcolor(COLOR_ORANGE);
        mes("Hello, World! こんにちは世界!");
        palcolor(COLOR_YELLOW);
        mes("Hello, World! こんにちは世界!");
        palcolor(COLOR_GREEN);
        mes("Hello, World! こんにちは世界!");
        palcolor(COLOR_SKYBLUE);
        mes("Hello, World! こんにちは世界!");
        
        pos(DISP_RES_X / 2, _y);
        palcolor(COLOR_BLUE);
        mes("Hello, World! こんにちは世界!");
        palcolor(COLOR_PURPLE);
        mes("Hello, World! こんにちは世界!");
        palcolor(COLOR_BLACK);
        mes("Hello, World! こんにちは世界!");
        palcolor(COLOR_DARKGRAY);
        mes("Hello, World! こんにちは世界!");
        palcolor(COLOR_LIGHTGRAY);
        mes("Hello, World! こんにちは世界!");
    }
    
    if(modeframe >= 300){
        next_mode();
    }
}


void frame_demo3(){
    if(modeframe == 0){
        set_flip_mode(0);
        setDisplayMode(SCREEN_FULLWIDTH_COLOR);
        clrgraph(1);
        
        font(nullptr, 16);
        palcolor(COLOR_BLACK);
        pos((DISP_RES_X - 11 * 16) / 2, 32);
        mes("映像グリッチテスト 1");
        pos((DISP_RES_X - 19 * 16) / 2, 48);
        mes("Video Glitch Test 1");
        
        font(nullptr, 8);
        pos(32, 80);
        mes("意図的にVsync信号を送出しない(その時間はVblank信号を流す)ことにより、\n映像グリッチを引き起こします。");
        mes("The video will be glitched if the program \nstops sending Vsync intentionally. \nIt sends Vblanks instead at the timing.");
        
        mes("\n有効信号として扱われ受像機に映るかどうか、またグリッチが発生するかどうかは、\n受像機次第となります。");
        mes("It depends on the sink devices whether \nthe screen shows as it is dealt as active \nvideo signal, and the glitch occurs.");
        
        pos((DISP_RES_X - 17 * 8) / 2, 200);
        mes("まだグリッチは有効化されていません");
        pos((DISP_RES_X - 17 * 8) / 2, 208);
        mes("NOT GLITCHING YET");
    }
    
    if(modeframe == 300){
        palcolor(COLOR_RED);
        boxf(
            (DISP_RES_X - 17 * 8) / 2 - 2,
            200 - 2,
            (DISP_RES_X + 17 * 8) / 2 + 2,
            216 + 2
        );
        palcolor(COLOR_WHITE);
        boxf(
            (DISP_RES_X - 17 * 8) / 2 - 0,
            200 - 0,
            (DISP_RES_X + 17 * 8) / 2 + 0,
            216 + 0
        );
        palcolor(COLOR_BLACK);
        pos((DISP_RES_X - 10 * 8) / 2, 200);
        mes("グリッチは有効です!");
        pos((DISP_RES_X - 17 * 8) / 2, 208);
        mes("GLITCH ACTIVATED!");
        
        
        vsync_mode(1);
    }

    if(modeframe >= 900){
        vsync_mode(0);
        next_mode();
    }
}

void frame_demo4(){
    char s[20];
    
    if(modeframe == 0){
        set_flip_mode(0);
        setDisplayMode(SCREEN_FULLWIDTH_COLOR);
        clrgraph(1);
        
        font(nullptr, 16);
        palcolor(COLOR_BLACK);
        pos((DISP_RES_X - 11 * 16) / 2, 32);
        mes("映像グリッチテスト 2");
        pos((DISP_RES_X - 19 * 16) / 2, 48);
        mes("Video Glitch Test 2");
        
        font(nullptr, 8);
        pos(32, 80);
        mes("1ラインを強制的に切り上げることで、映像に横方向のグリッチを引き起こします。");
        mes("The program will glitch video \nhorizontally by stopping to send \nline buffers earlier than legit length.");
        
        pos((DISP_RES_X - 17 * 8) / 2, 200);
        mes("まだグリッチは有効化されていません");
        pos((DISP_RES_X - 17 * 8) / 2, 208);
        mes("NOT GLITCHING YET");
    }
    
    if(modeframe == 300){
        palcolor(COLOR_RED);
        boxf(
            (DISP_RES_X - 17 * 8) / 2 - 2,
            200 - 2,
            (DISP_RES_X + 17 * 8) / 2 + 2,
            216 + 2
        );
        palcolor(COLOR_WHITE);
        boxf(
            (DISP_RES_X - 17 * 8) / 2 - 0,
            200 - 0,
            (DISP_RES_X + 17 * 8) / 2 + 0,
            216 + 0
        );
        palcolor(COLOR_BLACK);
        pos((DISP_RES_X - 10 * 8) / 2, 200);
        mes("グリッチは有効です!");
        pos((DISP_RES_X - 17 * 8) / 2, 208);
        mes("GLITCH ACTIVATED!");
        
        trans_linebuf_length = LINEBUF_LEN - 4;

        
        snprintf(s, sizeof(s), "%u ", trans_linebuf_length);
        pos((modeframe - 300) / 60 * 32 + 32, 176);
        mes(s, 1);
    }
    
    if(modeframe > 300 && modeframe <= 600 && modeframe % 60 == 0){
        trans_linebuf_length = trans_linebuf_length - 8;

        snprintf(s, sizeof(s), "%u ", trans_linebuf_length);
        pos((modeframe - 300) / 60 * 32 + 32, 176);
        mes(s, 1);
    }

    if(modeframe > 600 && modeframe <= 900 && modeframe % 60 == 0){
        trans_linebuf_length = trans_linebuf_length + 8;
        
        snprintf(s, sizeof(s), "%u ", trans_linebuf_length);
        pos((modeframe - 600) / 60 * 32 + 32, 184);
        mes(s, 1);
    }

    if(modeframe == 960){
        trans_linebuf_length = LINEBUF_LEN;
        
        palcolor(COLOR_GREEN);
        boxf(
            (DISP_RES_X - 17 * 8) / 2 - 2,
            200 - 2,
            (DISP_RES_X + 17 * 8) / 2 + 2,
            216 + 2
        );
        palcolor(COLOR_WHITE);
        boxf(
            (DISP_RES_X - 17 * 8) / 2 - 0,
            200 - 0,
            (DISP_RES_X + 17 * 8) / 2 + 0,
            216 + 0
        );
        palcolor(COLOR_BLACK);
        pos((DISP_RES_X - 11 * 8) / 2, 200);
        mes("グリッチは終了しました");
        pos((DISP_RES_X - 15 * 8) / 2, 208);
        mes("GLITCH FINISHED");
    }
    
    if(modeframe >= 1080){
        next_mode();
    }
}


void frame_demo5(){
    if(modeframe == 0){
        set_flip_mode(1);
        setDisplayMode(SCREEN_FULLWIDTH_COLOR);
    }
    
    if(modeframe <= 4){
        clrgraph(1);
        
        pos((DISP_RES_X -  6 * 8) / 2, 64);
        mes("準備中...");
        pos((DISP_RES_X - 10 * 8) / 2, 64 + 8);
        mes("Preparing!");
        
        if      (modeframe == 0){
            for(uint i = 0; i < DEMO5_COUNT; i += 1){
                demo5_x[i] = (float)(rand() % ((DISP_RES_X - 32) * 10)) / 10;
            }
        }else if(modeframe == 1){
            for(uint i = 0; i < DEMO5_COUNT; i += 1){
                demo5_y[i] = (float)(rand() % ((DISP_RES_Y - 32 - 8 - 128) * 10)) / 10 + 128;
            }
        }else if(modeframe == 2){
            for(uint i = 0; i < DEMO5_COUNT; i += 1){
                demo5_xs[i] = (float)(rand() % 41 - 20) / 10;
            }
        }else if(modeframe == 3){
            for(uint i = 0; i < DEMO5_COUNT; i += 1){
                demo5_ys[i] = (float)(rand() % 41 - 20) / 10;
            }
        }else if(modeframe == 4){
            for(uint i = 0; i < DEMO5_COUNT; i += 1){
                demo5_c[i] = rand() % 52;
            }
        }
    }
    
    if(modeframe == 5){
        clrgraph(1);
    }
     
    if(modeframe >= 5){
        clrgraph(1);
        
        for(uint i = 0; i < DEMO5_COUNT; i += 1){
            demo5_x[i] += demo5_xs[i];
            demo5_y[i] += demo5_ys[i];
            
            if(demo5_x[i] < 0){
                demo5_x[i] = 0;
            }
            
            if(demo5_x[i] > DISP_RES_X - 32){
                demo5_x[i] = DISP_RES_X - 32;
            }
            
            if(demo5_y[i] < 0){
                demo5_y[i] = 0;
            }
            
            if(demo5_y[i] > DISP_RES_Y - 32){
                demo5_y[i] = DISP_RES_Y - 32;
            }
            
            palcolor(demo5_c[i]);
            boxf(demo5_x[i], demo5_y[i], demo5_x[i] + 32, demo5_y[i] + 32);
        }
        
        palcolor(COLOR_BLACK);
        font(nullptr, 16);
        pos((DISP_RES_X - 39 * 8) / 2, 32);
        mes("ダブルバッファ Double Buffering");
        
        font(nullptr, 8);
        pos(32, 56);
        mes("既定でバッファをメモリに2面分持ち、ダブルバッファリングができます。\n描画に時間がかかる場合でも、チラツキを起こさずに描けます。");
        mes("The program has two screen buffers by \ndefault, and double buffering is supported. \nIt does not flicker if it spends much time\n to draw.");
    }
    
    if(modeframe >= 60){
        set_flip_mode(0);
        next_mode();
    }
}