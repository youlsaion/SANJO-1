/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
#include "plaque.inc"

enum { ART_H = 140, STRIP_H = KNB_Y - ART_H };

static int full_art(void)
{
    return temple_mode() && (!proj.piece || proj.piece >= EN_RIVER);
}

static void nameplate(void)
{
    int index=proj.piece ? proj.piece-EN_RIVER+1 : 0;
    int width=proj.piece==EN_PALACE ? 28 : 56;
    uint16_t ink=RGB(10,12,15), paper=RGB(255,236,195);
    int w=width+32;
    cv_round(5,5,w,40,6,ink);
    for (int i=0;i<w-8;i++) {
        int t=(i*13+i*i*3)%17;
        cv_rect(i+9,4+t%3,1,41-(t%3)+(t%2),ink);
        cv_rect(i+9,8+t%2,1,34-t%2-t%3,mix(paper,RGB(222,186,131),t%3));
    }
    for (int y=0;y<28;y++) for (int x=0;x<width;x++) {
        unsigned a=(title_ink[index][y][x/16]>>(2*(x%16)))&3;
        px_blend(12+x,11+y,ink,(a*16+1)/3);
    }
    static const uint16_t seal[]={0x3bd,0x2a5,0x3bd,0x224,0x3ef,0x021,0x3bd,0x295,0x2b5,0x3bd};
    cv_round(width+15,20,14,15,1,RGB(192,45,26));
    for (int y=0;y<10;y++) for (int x=0;x<10;x++)
        if (seal[y]&(1<<x)) cv_rect(width+17+x,22+y,1,1,paper);
    const char *title=piece_name(proj.piece);
    int x=10+w;
    int y=!proj.piece || proj.piece==EN_PALACE || proj.piece==EN_SEOUL ? 8 : 16;
    if (proj.piece==EN_SNOW || proj.piece==EN_BAMBOO) y=5;
    /* Keep the narrow strokes legible against snow, leaves and lit roofs. */
    if (proj.piece) {
        cv_text(x-1,y,&FONT_S,title,ink);
        cv_text(x+1,y,&FONT_S,title,ink);
        cv_text(x,y-1,&FONT_S,title,ink);
        cv_text(x,y+1,&FONT_S,title,ink);
    }
    cv_text(x,y,&FONT_S,title,proj.piece ? paper : ink);
}

/* Small silhouettes in a 50 x 28 cell. */
static void instrument(int kind, int voice, int light)
{
    uint16_t gold=mix(K_BG,LAMP,light), rim=mix(K_BG,RGB(255,239,189),light);
    uint16_t wood=mix(K_BG,RGB(172,94,46),light);
    if (kind==SCENE_CHIME) {
        /* The suspension, clapper and dorsal attachment share one axis. */
        const int x=127;
        cv_rect(x-10,1,21,1,wood);
        cv_rect(x,2,1,3,rim);
        cv_rect(x-1,4,3,1,gold);
        cv_rect(x-3,5,7,1,gold);
        cv_rect(x-4,6,9,7,gold);
        cv_rect(x-5,13,11,2,gold);
        cv_rect(x-6,15,13,1,rim);
        cv_rect(x-3,7,1,5,rim);
        cv_rect(x-1,16,3,2,gold);
        cv_rect(x,18,1,5,rim);
        /* Slender fish, with a small forked tail. */
        cv_rect(x-4,23,6,3,gold);
        cv_rect(x-5,24,10,1,gold);
        cv_rect(x-3,24,1,1,K_BG);
        cv_rect(x+5,23,1,3,rim);
        cv_rect(x+6,22,1,2,rim);
        cv_rect(x+6,25,1,2,rim);
        for (int side=-1;side<=1;side+=2)
            for (int j=-3;j<=3;j++) cv_rect(x+side*(10-j*j/6),11+j,1,1,wood);
    } else if (kind==SCENE_WIND) {
        for (int i=0;i<46;i++) {
            int x=104+i,y=18-i/4;
            cv_rect(x,y,1,voice?4:6,i%12==1?wood:gold);
            cv_rect(x,y,1,1,rim);
            if (i>7 && i%5==0) cv_rect(x,y+2,2,2,K_BG);
        }
        if (voice) cv_rect(148,6,6,2,rim);
    } else if (kind==SCENE_LOW && voice==LOW_SAENG) {
        static const int top[] = {8,4,1,7,12,10,5,2,6};
        for (int i=0;i<9;i++) {
            cv_rect(116+3*i,top[i],2,21-top[i],gold);
            cv_rect(116+3*i,top[i],2,1,rim);
        }
        cv_round(114,19,31,8,4,wood);
        cv_rect(115,20,28,2,gold);
        for (int i=0;i<13;i++) cv_rect(103+i,15+i/2,1,3,rim);
    } else if (kind==SCENE_PLUCK || (kind==SCENE_LOW && voice)) {
        cv_round(104,9,46,15,3,wood);
        for (int i=0;i<4;i++) {
            cv_rect(106,11+i*3,42,1,rim);
            cv_rect(119+i*4,10+i*3,2,3,K_BG);
        }
        cv_rect(108,9,2,15,gold);
        if (kind==SCENE_LOW)
            for (int i=0;i<27;i++) cv_rect(114+i,28-i,3,1,gold);
        else if (voice) cv_rect(135,7,13,3,gold);
    } else if (kind==SCENE_STRIKE && !voice) {
        disc(125,16,12,gold);
        disc(125,16,10,wood);
        disc(125,16,9,gold);
        disc(125,16,4,rim);
        for (int i=0;i<15;i++) cv_rect(132+i,13+i,3,1,rim);
        cv_disc(132,13,4,wood);
    } else if (kind==SCENE_STRIKE) {
        cv_rect(104,5,46,2,gold);
        for (int i=0;i<4;i++) {
            int x=109+i*10;
            cv_rect(x,7,1,5,rim);
            if (voice==1) {
                cv_round(x-3,11,7,10+i,3,gold);
                cv_rect(x-4,19+i,9,2,rim);
            } else for (int j=0;j<9;j++) cv_rect(x-3+j,11+(j<3?3-j:j-3),1,4,rim);
        }
    } else {
        for (int i=0;i<42;i++) cv_rect(106+i,15+(int)(5*fm_sinf(.30f*i)),1,2,gold);
    }
}

/* Read the last 2.4 seconds in twelve cells, oldest on the left.
 * Each group of four gets a wider gutter, as on the original display. */
static void jeonggan(uint32_t head)
{
    unsigned q[EN_INK_ROWS][12]={{0}};
    for (int n=0;n<48;n++){
        uint32_t w=en_ink[(head-1-n)%EN_INK_RING];
        for(int r=0;r<EN_INK_ROWS;r++){
            unsigned a=(w>>(8*r))&255;
            if(a>q[r][11-n/4])q[r][11-n/4]=a;
        }
    }

    const uint16_t wood=RGB(107,68,43), line=RGB(164,113,70);
    for(int j=0;j<3;j++){
        int left=3+32*j;
        cv_rect(left,1,30,30,wood);
        cv_rect(left,2,30,1,line);
        cv_rect(left+1,3,28,26,RGB(49,31,26));
        for(int r=0;r<4;r++)for(int i=0;i<4;i++){
            int x=left+3+6*i,y=4+6*r,k=j*4+i;
            int a=q[r][k];
            uint16_t c=mix(RGB(47,55,53),RGB(255,170,62),a?(6+10*a/16)*(k+8)/19:0);
            cv_rect(x,y,5,5,c);
            if(a)cv_rect(x+1,y+1,3,3,mix(c,RGB(255,242,181),a*(k+5)/16));
            if((i==0||i==3)&&(r==0||r==3)){
                cv_rect(x+(i?1:3),y+(r?1:0),1,4,wood);
                cv_rect(x+(i?1:0),y+(r?1:3),4,1,wood);
            }
        }
        cv_rect(left+1,28,28,1,line);
        cv_rect(left+27,4,1,23,line);
        cv_rect(left+1,4,1,23,line);
        cv_rect(left+14,14,3,3,wood);
        cv_rect(left+15,15,1,1,RGB(238,183,99));
    }
}

static void performance(uint32_t h)
{
    uint32_t now=plat_ms();
    unsigned beat = ui.motion_ms / 125u;
    unsigned fade_step = ui.transition ? (now-ui.transition_ms)/80u : 16u;
    h = hash(h,fade_step | (unsigned)ui.from_piece<<8);
    int msg=now<ui.msg_until;
    /* Moon is a solo string piece. The pluck replaces Sanmun's gong clock. */
    unsigned age=(now-ui.hit_ms)/100u;
    int ripple=proj.piece==EN_MOON && (ui.voice&255)==SCENE_PLUCK &&
               en_playing && !en_frozen && age<48;
    h=hash(hash(h,beat),ripple?age+1:0);
    if (msg) h=hash(h,ui.msg_until);
    if (h!=ui.sig[0]) {
        ui.sig[0]=h;
        cv_begin(240,ART_H,K_BG);
        piece_view(proj.piece,beat);
        if (ripple) for (int a=(int)age;a>=0;a-=12) {
            int r=5+a*3/2;
            for (int x=-r;x<=r;x++) {
                int dy=(r*r-x*x)/(10*r);
                uint16_t c=mix(K_ACC,RGB(39,72,85),a/3);
                cv_rect(159+x,108+dy,1,1,c);
                cv_rect(159+x,108-dy,1,1,c);
            }
        }
        nameplate();
        if (msg && ui.tour_hint) {
            cv_round(16, 81, 208, 48, 7, K_BG);
            for (int i=0; i<7; ++i) cv_rect(42+i,129+i,13-2*i,1,K_BG);
            text_c(120, 85, &FONT_B, ui.msg[0], K_ACC);
            text_c(120, 106, &FONT_S, ui.msg[1], K_TEXT);
        } else if (msg) {
            cv_round(5,112,230,23,4,K_BG);
            int x=cv_text(11,115,&FONT_B,ui.msg[0],K_TEXT);
            if (ui.note_hint) draw_pitch(x+8,117,ui.note_hint-1,1,K_ACC);
            else if (ui.mode_hint) {
                x=draw_label(x+8,117,mode_labels[ui.mode_hint-1],K_ACC);
                cv_text(x+6,116,&FONT_S,ui.mode_hint==4 ? "Yukjabaegi" : ui.msg[1],K_TEXT);
            } else cv_text(x+8,115,&FONT_B,ui.msg[1],K_ACC);
        }
        screen_blit(0,0);
    }
    int live=en_playing && !en_frozen;
    unsigned elapsed=now-(ui.chime_live ? ui.chime_ms : ui.hit_ms);
    unsigned active=ui.chime_live ? SCENE_CHIME : ui.voice;
    int kind=active&255, voice=active>>8;
    int fade=elapsed>=1600 ? 0 : 1600-(int)elapsed;
    int light=live ? 5+(11*fade*fade+1280000)/2560000 : 5;
    h=hash(active,light | (live<<8) | (en_playing<<9));
    uint32_t head=en_ink_head;
    h=hash(h,head);
    if (ui.sig[1]==h) return;
    ui.sig[1]=h;
    cv_begin(240,STRIP_H,K_BG);
    jeonggan(head);
    if (kind) instrument(kind,voice,light);
    const char *name=scene_name(kind|((uint32_t)voice<<24));
    text_c(196,8,text_w(&FONT_S,name)>82?&FONT_XS:&FONT_S,name,
           mix(K_BG,RGB(255,239,203),live && kind?light:10));
    screen_blit(0,ART_H);
}
