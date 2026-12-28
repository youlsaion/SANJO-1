/* SPDX-License-Identifier: MPL-2.0
 * Shared tiled roof silhouette. The eave curves up at each end. */
static void tiled_roof(int x, int y, int w, uint16_t tile, uint16_t trim)
{
    for (int i=-w; i<=w; i++) {
        int d=i<0?-i:i;
        int eave=y-d*d*6/(w*w);
        int rise=3+(w-d)*(w-d)*14/(w*w);
        cv_rect(x+i,eave-rise,1,rise,i%6 ? tile : mix(tile,trim,4));
        cv_rect(x+i,eave,1,2,trim);
    }
    cv_rect(x-w/3,y-17,2*w/3,3,tile);
}

static void pavilion(int x,int y,int w,int palace)
{
    uint16_t post=palace?RGB(151,47,32):INK_NIGHT;
    uint16_t green=palace?RGB(20,112,87):RGB(52,83,104);
    cv_rect(x-w+6,y+1,2*w-12,5,green);
    for (int i=-2;i<=2;i++) {
        int col=x+i*(w-9)/2;
        cv_rect(col-2,y+4,5,21,post);
        cv_rect(col-4,y+3,9,3,palace?LAMP:green);
        if (i<2) {
            cv_rect(col+5,y+6,2,4,INK_NIGHT);
            cv_rect(col+4,y+9,4,6,LAMP);
        }
    }
    cv_rect(x-w+5,y+23,2*w-10,4,post);
    tiled_roof(x,y,w,INK_NIGHT,green);
}

static void collection_view(int piece,unsigned beat)
{
    uint16_t ivory=RGB(237,244,231);
    if (piece==EN_MOON) {
        sky_wash(INK_NIGHT,RGB(105,87,144),77);
        star_field();
        disc(163,32,19,ivory);
        cv_rect(0,77,240,32,RGB(29,53,94));
        for (int y=0;y<13;y++) {
            int w=4+(y*23)%17;
            cv_rect(163-w+(y%3)*3,79+2*y,w*2,1,mix(ivory,INK_NIGHT,4+y/2));
        }
        pavilion(90,54,38,0);
        cv_rect(0,77,126,5,INK_NIGHT);
        for (int x=0;x<109;x++) cv_rect(x,82,1,27-x/4,INK_NIGHT);
    } else if (piece==EN_RAIN) {
        sky_wash(RGB(33,50,70),RGB(129,151,154),109);
        cv_rect(0,78,240,31,RGB(43,51,63));
        for (int x=0;x<240;x+=24) {
            cv_rect(x,82,20,23,RGB(244,167,92));
            for (int j=3;j<20;j+=5) cv_rect(x+j,82,1,23,INK_NIGHT);
            cv_rect(x,90,20,2,INK_NIGHT);
            cv_rect(x,98,20,2,INK_NIGHT);
        }
        tiled_roof(139,77,119,INK_NIGHT,RGB(80,101,111));
        for (unsigned i=0;i<93;i++) {
            int x=i*79%239,y=(i*37+i*i*7+beat*13)%102;
            cv_rect(x,y,1,3,K_DIM);
            cv_rect(x-1,y+3,1,3,K_DIM);
        }
    } else if (piece==EN_PALACE) {
        sky_wash(RGB(74,129,142),RGB(250,188,119),109);
        disc(202,36,15,LAMP);
        for (int x=0;x<240;x+=54) pavilion(x,81,31,1);
        pavilion(141,31,46,1);
        pavilion(141,64,76,1);
        for (int i=0;i<5;i++)
            cv_rect(74-i*3,91+3*i,134+i*6,3,mix(INK_NIGHT,ivory,12-i));
    } else if (piece==EN_SNOW) {
        sky_wash(RGB(44,64,98),RGB(195,212,226),109);
        cv_rect(0,89,240,20,ivory);
        pavilion(147,63,39,0);
        for (int x=-38;x<39;x++) cv_rect(147+x,58-x*x/275,1,3,ivory);
        for (int i=0;i<8;i++) {
            int x=i<5?8+21*i:194+16*(i-5);
            for (int y=0;y<48;y++) {
                int w=2+y/5+(y%16)/3;
                cv_rect(x-w,44+y+(i%3)*4,2*w,1,y%16<4?ivory:RGB(27,62,78));
            }
        }
        for (unsigned i=0;i<83;i++)
            cv_rect(i*59%238,((i*41+i*i*11)%997+beat*4)%98,1+i%2,1+i%2,ivory);
    } else {
        int sea=piece==EN_SEA;
        sky_wash(sea?RGB(77,104,125):RGB(53,116,132),sea?ivory:RGB(252,206,136),109);
        disc(159,35,sea?13:16,sea?ivory:LAMP);
        for (int k=0;k<3;k++) for (int x=0;x<240;x++) {
            int y=55+k*10+(int)((sea?4:10)*fm_sinf(.061f*x+k*2));
            cv_rect(x,y,1,109-y,mix(RGB(12,63,74),ivory,(sea?13:9)-k*3));
        }
        if (sea) {
            for (int i=0;i<46;i++) cv_rect((i*73+beat*3)%235,77+i*13%31,4+i%11,1,ivory);
            cv_rect(136,77,23,3,INK_NIGHT);
            for (int i=0;i<19;i++) cv_rect(148-i/2,56+i,1+i/2,1,INK_NIGHT);
        } else {
            for (int i=0;i<42;i++) {
                int x=145+(int)((i+7)*fm_sinf(.17f*i)),w=2+i/2;
                cv_rect(x-w,67+i,w*2,1,RGB(132,202,189));
                cv_rect(x-w,67+i,2,1,ivory);
            }
        }
    }
}
