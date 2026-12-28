/* SPDX-License-Identifier: MPL-2.0
 * Sanmun, a candlelit hermitage above a mountain stream. */
#pragma once

static void stream_rock(int x,int y,int r)
{
    for (int j=-r;j<=r;j++) {
        int a=j<0?-j:j, skew=(x*7+y)%5-2;
        int h=(r*r-a*a)*(4+x%4)/(9*r)+skew*j/9;
        if (h<1) continue;
        cv_rect(x+j,y-h,1,h+1,RGB(10,26,39));
        cv_rect(x+j,y-h,1,1+h/(j>skew?2:4),RGB(36,58,70));
        if (j>skew-r/4 && j<r*2/3) cv_rect(x+j,y-h,1,1,RGB(67,93,99));
    }
}

static void grove(int x,int y,int r,int gold)
{
    uint16_t shade=gold?RGB(93,61,34):RGB(12,42,47);
    uint16_t leaf=gold?RGB(164,103,39):RGB(33,78,74);
    for (int i=-r;i<=r;i++) {
        int h=r-i*i/r, n=(i*i+7*x+13*y)%5;
        cv_rect(x+i,y-h+n,1,h+h/2+1,shade);
        cv_rect(x+i,y-h+n,1,h/3+1,leaf);
        if (n<2) cv_rect(x+i,y-h+n,2,1,gold?RGB(223,157,66):RGB(72,109,89));
    }
}

static void mountain_gate(unsigned phase)
{
    static const uint8_t flame[]={2,3,2,1,2,2,3,4,3,2,1,0,1,2,3,2};
    int glow=flame[phase%16];
    uint16_t ink=RGB(7,18,30), wood=RGB(73,44,32), amber=RGB(255,176,74);
    sky_wash(RGB(8,18,42),RGB(63,115,123),87);
    star_field();
    for (int k=0;k<2;k++) for (int x=0;x<240;x++) {
        int y=37+k*18+(int)(13*fm_sinf(.045f*x+k)+5*fm_sinf(.105f*x))+x*7%4;
        cv_rect(x,y,1,103-y,k?RGB(22,56,65):RGB(32,67,84));
    }
    /* The far bank and the layered foothills behind the tiled roof. */
    for (int i=0;i<18;i++) grove(14*i,49+i*13%26,14+i%6,i==5 || i==12);
    cv_rect(0,83,240,57,RGB(14,36,41));
    for (int y=94;y<140;y++) {
        int d=y-94, x=165-d*2+d*d/45, w=11+d;
        cv_rect(x-w,y,2*w,1,mix(RGB(43,85,91),INK_NIGHT,d/3));
        if (d%4!=0) {
            int shift=(d*11+phase%3)%9;
            cv_rect(x-w+shift,y,w/3,1,RGB(65,106,111));
            if (d>9) cv_rect(x-6+shift,y,4+d%11,1,mix(amber,INK_NIGHT,6+d/5-glow/2));
        }
    }
    for (int i=0;i<10;i++) stream_rock(10+20*i,100+i*7%8,17+i%6);
    for (int i=0;i<7;i++) {
        stream_rock(130-i*13,110+i*5+i%3,10+i*7%13);
        stream_rock(185+i*7,104+i*6,12+i*9%13);
    }
    /* A timber corner facing the stream, paper doors lit from within. */
    for (int x=77;x<=157;x++) {
        int d=x<111?111-x:x-111, base=92-d/7;
        cv_rect(x,54,1,base-54,wood);
        cv_rect(x,base,1,4,ink);
        cv_rect(x,base+1,1,1,RGB(126,88,60));
        if (x%9<2) continue;
        int z=x<111?94:134, dist=x>z?x-z:z-x;
        for (int y=61;y<base-6;y++) {
            int dy=y-75, t=(x<111?8:13)+glow-(dist*dist+dy*dy)/14;
            uint16_t c=mix(RGB(67,38,29),amber,t);
            if (y==66 || y==73 || y==80 || x%9==5) c=mix(c,wood,9);
            cv_rect(x,y,1,1,c);
        }
    }
    for (int x=73;x<=161;x++) {
        int d=x<111?111-x:x-111, base=92-d/7;
        cv_rect(x,base-9,1,2,ink);
        cv_rect(x,base-10,1,1,RGB(172,116,67));
        if (x%5==0) cv_rect(x,base-9,2,10,ink);
        if (x==77 || x==110 || x==156) cv_rect(x,55,3,base-55,ink);
    }
    /* Swept corners and a moonlit ridge. */
    for (int x=61;x<=174;x++) {
        int d=x<110?110-x:x-110;
        int hip=x<98?98-x:x>143?x-143:0;
        int top=35+hip*14/37, bottom=59-d*d/315;
        cv_rect(x,top,1,bottom-top+1,d%4?RGB(28,46,68):RGB(53,76,94));
        cv_rect(x,top,1,1,RGB(126,153,162));
        cv_rect(x,bottom,1,3,ink);
        cv_rect(x,bottom,1,1,RGB(83,111,126));
    }
    cv_rect(97,33,47,3,RGB(74,100,118));
    cv_rect(98,33,45,1,RGB(165,182,178));
    for (int i=0;i<22;i++) cv_rect(110-i,35+i,2,1,RGB(109,135,147));
    /* Dark trunks frame the clearing. */
    for (int y=20;y<97;y++) {
        cv_rect(196+(y-62)*(y-62)/119,y,3+y/22,1,ink);
        if (y<63) cv_rect(196-(63-y)/2,y,3,1,ink);
    }
    for (int i=0;i<9;i++) grove(171+10*i,19+i*17%22,12+i%5,i%3==0);
    for (int i=0;i<6;i++) grove(i*11,58+i*13%28,14+i%6,i==4);
    for (int i=0;i<5;i++) grove(i*13,109+i*7%23,16,i==2);
    grove(233,119,20,0);
    grove(216,139,17,0);
}
