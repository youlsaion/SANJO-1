/* SPDX-License-Identifier: MPL-2.0
 * Bukak Skyway, looking down across the river from the snowy terrace. */
static void bukak_snow(unsigned beat)
{
    uint16_t snow=RGB(217,231,246),blue=RGB(112,150,186);
    uint16_t gold=RGB(255,188,72),fire=RGB(255,235,164),wood=RGB(112,54,36);
    sky_wash(RGB(10,20,46),RGB(144,118,139),67);
    for (int x=0;x<240;x++) {
        int y=51+(int)(5*fm_sinf(.067f*x)+3*fm_sinf(.121f*x));
        cv_rect(x,y,1,98-y,RGB(40,53,82));
    }
    cv_rect(194,30,2,17,INK_NIGHT);
    cv_rect(192,34,6,4,INK_NIGHT);
    cv_rect(192,35,6,1,LAMP);
    cv_rect(194,28,2,2,NEON);
    towers(70,13,RGB(52,63,90),RGB(255,211,158));
    for (int i=0;i<3;i++) {
        int x=i==0?33:i==1?176:213,h=i==1?24:19;
        cv_rect(x,70-h,7,h,RGB(24,34,60));
        cv_rect(x+1,70-h,5,1,NEON);
        for (int j=0;j<3;j++)
            cv_rect(x+1+2*j,73-h,1,h-5,j==1?blue:RGB(255,215,162));
    }
    for (int i=0;i<335;i++) {
        int x=i*73%240,y=53+(i*i*7+i*31)%997%17;
        cv_rect(x,y,1+i%2,1,i%3?RGB(137,170,211):fire);
    }
    cv_rect(0,70,240,14,RGB(32,56,88));
    for (int x=0;x<240;x++) {
        int y=71+(x*3/40)%9;
        cv_rect(x,y,1,1,gold);
        if (x%5==0) cv_rect(x,y-2,1,2,fire);
        if (x%7==0) cv_rect(x,y+2,1,3,RGB(147,109,84));
    }
    towers(95,12,RGB(20,35,57),RGB(156,202,244));
    for (int i=0;i<104;i++) cv_rect(i*53%238,83+i*37%13,2,1,i%4?gold:fire);
    for (int y=94;y<140;y++) {
        int d=y-94, x=120+d*d/54;
        cv_rect(0,y,240,1,mix(blue,snow,d/3));
        cv_rect(x-12-d/3,y,24+2*d/3,1,mix(fire,snow,d/2));
        if (d>22 && d%3==0) cv_rect(x-20+(d%2)*5,y,3,2,blue);
        if (d>21) for (int side=-1;side<=1;side+=2) {
            int post=x+side*(14+d/3);
            cv_rect(post,y-6,3,1,INK_NIGHT);
            if (d%6==0) cv_rect(post,y-6,1,7,INK_NIGHT);
        }
    }
    for (int i=0;i<12;i++) {
        static const uint8_t pine[][3]={{1,116,35},{16,109,17},{33,115,22},{52,107,14},
            {181,109,17},{206,115,27},{223,112,20},{239,119,37},
            {9,138,31},{46,134,22},{198,136,19},{225,139,30}};
        int x=pine[i][0],base=pine[i][1],h=pine[i][2];
        cv_rect(x-1,base-h,3,h,INK_NIGHT);
        for (int j=0;j<3;j++) for (int k=0;k<10;k++) {
            int w=1+k*(j+2)/4;
            cv_rect(x-w,base-h+j*(h-8)/3+k,2*w+1,1,k<5?snow:RGB(17,52,67));
        }
    }
    /* Lit interior, timber columns, and a faceted railing. */
    for (int i=-37;i<=37;i++) {
        int a=i<0?-i:i, y=114-(a>16?(a-16)/3:0);
        cv_rect(120+i,y,1,5,INK_NIGHT);
        cv_rect(120+i,y-9,1,10,wood);
        cv_rect(120+i,y-8,1,1,gold);
        cv_rect(120+i,y-3,1,1,gold);
        if (i%5==0) cv_rect(120+i,y-9,1,9,INK_NIGHT);
        cv_rect(120+i,y-14,1,5,RGB(205,126,51));
        cv_rect(120+i,79,1,y-93,mix(wood,RGB(255,137,37),a%22>6?9:2));
        cv_rect(120+i,83,1,2,RGB(254,169,56));
    }
    for (int i=-3;i<=3;i++) {
        int x=120+10*i;
        cv_rect(x-4,91,9,6,RGB(152,77,34));
        cv_rect(x-3,92,7,4,INK_NIGHT);
        cv_rect(x-3,97,7,1,gold);
    }
    for (int i=-3;i<=3;i+=2) {
        int x=120+i*11;
        cv_rect(x-2,75,5,26,wood);
        cv_rect(x-1,78,2,23,gold);
        cv_rect(x,81,1,19,fire);
        cv_rect(x-4,78,9,4,gold);
        cv_rect(x-2,82,5,2,fire);
    }
    for (int i=-49;i<=49;i++) {
        int a=i<0?-i:i,top=43+a*37/49-a*a/200;
        int bottom=76-a*a/300;
        cv_rect(120+i,top,1,bottom-top+1,INK_NIGHT);
        cv_rect(120+i,top+2,1,bottom-top-2,i%4?(a<15?snow:blue):RGB(74,109,152));
        cv_rect(120+i,top+1,1,1,snow);
        cv_rect(120+i,bottom,1,2,INK_NIGHT);
        cv_rect(120+i,bottom+2,1,2,i%4?gold:fire);
        if (a<38) cv_rect(120+i,bottom+4,1,2,wood);
    }
    for (int j=0;j<33;j++) for (int side=-1;side<=1;side+=2) {
        int x=120+side*(j*2/3-j*j/140);
        cv_rect(x-1,43+j,3,1,INK_NIGHT);
        cv_rect(x,43+j,1,1,snow);
    }
    cv_rect(119,32,3,13,INK_NIGHT);
    cv_disc(120,39,4,INK_NIGHT);
    cv_rect(117,37,6,1,snow);
    for (unsigned i=0;i<85;i++) {
        int x=(i*71+beat)%240,y=((i*41+i*i*11)%997+beat*(3+i%3))%140;
        if (x>78 && x<162 && y>43 && y<116 && i%3) continue;
        cv_rect(x,y,1+(i%6==0),1+(i%6==0),i%3?snow:blue);
    }
}

/* A long ridge with short swept hips over the two painted galleries. */
static void gate_roof(int y,int half)
{
    int ridge=half-17;
    for (int i=-half;i<=half;i++) {
        int a=i<0?-i:i, hip=a>ridge?a-ridge:0;
        int top=y-14+hip*6/17;
        int bottom=y-hip*hip/43;
        cv_rect(120+i,top,1,bottom-top+1,i%3?RGB(27,51,68):INK_NIGHT);
        cv_rect(120+i,top,1,1,RGB(86,135,146));
        cv_rect(120+i,bottom,1,2,RGB(30,37,50));
    }
    cv_rect(120-ridge,y-15,ridge*2+1,2,RGB(48,54,74));
    for (int side=-1;side<=1;side+=2) {
        cv_rect(119+side*ridge,y-17,2,3,RGB(229,219,196));
        cv_rect(119+side*half,y-10,2,3,INK_NIGHT);
    }
    cv_rect(119-ridge,y+2,2*ridge+3,7,RGB(124,55,40));
    cv_rect(119-ridge,y+3,2*ridge+3,3,RGB(23,98,92));
    for (int x=120-ridge;x<=120+ridge;x+=5) {
        cv_rect(x,y+2,2,6,RGB(169,72,41));
        cv_rect(x,y+3,2,2,LAMP);
    }
}

static void gwanghwamun(void)
{
    uint16_t stone=RGB(120,151,156), arch=RGB(182,174,146);
    sky_wash(INK_NIGHT,RGB(74,137,151),106);
    star_field();
    disc(194,31,14,RGB(255,217,147));
    cv_rect(167,36,34,1,RGB(206,186,143));
    cv_rect(185,40,39,1,RGB(166,159,135));
    for (int k=0;k<2;k++) for (int x=0;x<240;x++) {
        int y=69+k*17+(int)(11*fm_sinf(.047f*x+2*k)+5*fm_sinf(.11f*x))+x*13%3;
        cv_rect(x,y,1,126-y,k?RGB(24,54,67):RGB(47,88,102));
    }
    for (int y=126;y<140;y++) {
        cv_rect(0,y,240,1,mix(RGB(41,67,81),INK_NIGHT,y-126));
        if (y%3) for (int i=-1;i<=1;i++)
            cv_rect(112+i*29+y*7%6,y,14-(y-126)/2,1,mix(RGB(236,149,76),INK_NIGHT,y-119));
    }
    /* The tiled side walls step down from the central stone platform. */
    for (int x=0;x<240;x++) {
        int d=x<120?120-x:x-120;
        int y=88+(d>36?1+(d-37)/16:0)*4;
        cv_rect(x,y,1,126-y,mix(stone,RGB(36,64,80),d/11));
        cv_rect(x,y,1,1,arch);
        cv_rect(x,123,1,3,RGB(49,75,89));
        if (d>36) {
            cv_rect(x,y-5,1,5,x%3?RGB(32,56,72):INK_NIGHT);
            cv_rect(x,y-6,1,1,RGB(106,117,142));
            cv_rect(x,y-1,1,1,INK_NIGHT);
        }
    }
    for (int i=-5;i<=5;i++) cv_rect(117+7*i,84,6,5,stone);
    for (int i=-1;i<=1;i++) {
        int r=i?7:9, cx=120+i*29;
        for (int x=-r-2;x<=r+2;x++) {
            for (int y=0;y<=r+2;y++) {
                int d=x*x+y*y;
                if (d<=(r+2)*(r+2))
                    cv_rect(cx+x,112-y,1,1,d<=r*r?INK_NIGHT:arch);
            }
        }
        cv_rect(cx-r-2,113,2*r+5,13,arch);
        for (int y=113;y<126;y++)
            cv_rect(cx-r,y,2*r+1,1,mix(INK_NIGHT,RGB(199,105,49),(y-113)*(y-113)/12));
        for (int side=-1;side<=1;side+=2)
            cv_rect(cx+side*(r-2),115,2,4,LAMP);
    }
    gate_roof(51,39);
    gate_roof(75,45);
    cv_rect(112,53,17,6,LAMP);
    for (int i=0;i<3;i++) {
        cv_rect(114+i*5,54,3,1,INK_NIGHT);
        cv_rect(115+i*5,55,1,3,INK_NIGHT);
        cv_rect(114+i*5,56,3,1,INK_NIGHT);
    }
}

static void collection_view(int piece,unsigned beat)
{
    uint16_t ivory=RGB(237,244,231);
    if (piece==EN_MOON) {
        moon_hills();
    } else if (piece==EN_RAIN) {
        night_bus(beat);
    } else if (piece==EN_PALACE) {
        gwanghwamun();
    } else if (piece==EN_SNOW) {
        bukak_snow(beat);
    } else {
        int sea=piece==EN_SEA;
        sky_wash(sea?RGB(77,104,125):RGB(53,116,132),sea?ivory:RGB(252,206,136),109);
        disc(194,35,sea?13:16,sea?ivory:LAMP);
        for (int k=0;k<3;k++) for (int x=0;x<240;x++) {
            int y=55+k*10+(int)((sea?4:10)*fm_sinf(.061f*x+k*2));
            cv_rect(x,y,1,140-y,mix(RGB(12,63,74),ivory,(sea?13:9)-k*3));
        }
        if (sea) {
            for (int i=0;i<87;i++) cv_rect((i*73+beat*3)%235,77+i*13%62,4+i%11,1,ivory);
            cv_rect(136,77,23,3,INK_NIGHT);
            for (int i=0;i<19;i++) cv_rect(148-i/2,56+i,1+i/2,1,INK_NIGHT);
        } else {
            for (int i=0;i<73;i++) {
                int x=145+(int)((i+7)*fm_sinf(.17f*i)),w=2+i/2;
                cv_rect(x-w,67+i,w*2,1,RGB(132,202,189));
                cv_rect(x-w,67+i,2,1,ivory);
                if (i%4==1) cv_rect(x-w/2,67+i,w/2,1,RGB(186,225,202));
            }
        }
    }
}
