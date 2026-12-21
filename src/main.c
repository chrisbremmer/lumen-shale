#include <gb/gb.h>
#include <gb/cgb.h>

/* Lumen Shale. A stroke costs one wax and changes the leading hand. */
typedef uint8_t U;
#define INK RGB(2,3,7)
static const uint16_t colors[] = {
    INK, RGB(7,10,15), RGB(12,19,21), RGB(25,31,28),
    INK, RGB(17,8,3), RGB(31,15,3), RGB(31,26,10),
    INK, RGB(14,3,6), RGB(29,6,6), RGB(31,14,12),
    INK, RGB(5,7,11), RGB(7,11,16), RGB(12,16,20),
    INK, RGB(3,12,16), RGB(3,25,23), RGB(26,31,25),
    INK, RGB(9,8,18), RGB(16,17,31), RGB(31,28,26),
    INK, RGB(11,6,12), RGB(29,11,13), RGB(31,28,14),
    INK, RGB(5,7,11), RGB(6,9,14), RGB(9,13,17)
};
/* Four pixels per cell. Dots, shadows, stone, light. */
static const char plates[3][24][25] = {{
 "........................",
 "...........+o+..........",
 "....+...+oo###oo+.......",
 ".......o###o+o###o......",
 ".....+##o+oo+oo+o##+....",
 "....+##++oo...oo++##+...",
 "....o#+oo+.....+oo+#o...",
 "...+##o+..+ooo+..+o##+..",
 "...o#++..o#####o..++#o..",
 "..+#o+..o#o+..o#o..+o#+.",
 "..o##..+#o..+..o#+..##o.",
 "..+#o..o#..o#o..#o..o#+.",
 "..+#o..o#..+##oo#o..o#+.",
 "...##..+#o..+o##o+.+##..",
 "...o#o..o#o..+++..oo#o..",
 "...+##o..o##o+++oo#o#o..",
 "....o##o..+o#####o+.#o..",
 ".....o##o+..++++...o#o..",
 "..+...+###oo+...++oo#o..",
 "........oo####ooo++o#o..",
 "..........++oo###ooo#o..",
 "..............++oo##o+..",
 "....+...................",
 "........................"
},{
 "........................",
 ".....+...........+......",
 "............+...........",
 "..........+oo+..........",
 ".........o#o#+..........",
 "........o#o+#o.....+....",
 ".......o#o+o#o.....++o#.",
 "......+oo+..o+....+o##o.",
 "....ooo+..o..o...oo#oo+.",
 "...o###o+.#+.#.o.+#oo+..",
 "..o#o+##oo#oo#o#oo#o+...",
 ".o##.+##+.#..#.#.o#o....",
 ".######o###########.....",
 "..oo+o#o.+#.+#.+#o#o....",
 "...o##o..#o.oo..o+o#o+..",
 "....++..o#.+#..oo.+o##o.",
 ".......+#..oo..o+...+o#.",
 "........+.+#..o+......+.",
 "...+......oo.o+.........",
 "..........+oo+..........",
 "............+......+....",
 "........+...............",
 "........................",
 "........................"
},{
 "........................",
 "....+..............+....",
 ".........o....o.........",
 "........+o+..+o+........",
 "..++.....+#..#+.....++..",
 ".o##oo+...o##o...+oo##o.",
 ".#oo###o+.o##o.+o###oo#.",
 ".#o++oo##oo##oo##oo++o#.",
 ".o#o##+oo+o##o+oo+##o#o.",
 "..#o##o+oo+##+oo+o##o#..",
 "..o#o+o++oo##oo++o+o#o..",
 "...o#oo##o+##+o##oo#o...",
 "....+o##oo+##+oo##o+....",
 "....o#oo+oo##oo+oo#o....",
 "...o#o+oo+o##o+oo+o#o...",
 "...o#o##o.o##o.o##o#o...",
 "...+##oo+o+##+o+oo##+...",
 "....o##oo+.oo.+oo##o....",
 "....o#o+...++...+o#o....",
 "....o#+....++....+#o....",
 "...+o+............+o+...",
 "...o+......+.......+o...",
 "........................",
 "........................"
}};
static const U glyphs[][7] = {
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{15,16,16,16,16,16,15},
 {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
 {15,16,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
 {7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},
 {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
 {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,6,8,16,31},
 {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
 {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
 {14,17,17,15,1,1,14},
 {0},{2,6,14,31,14,6,2},{8,12,14,31,14,12,8},{0,4,4,31,4,4,0},
 {1,1,2,4,8,16,16},{4,4,4,4,4,0,4},{0,0,0,31,0,0,0},
 {4,4,14,31,14,4,4},{0,0,0,0,0,0,4},{0,4,14,31,4,4,0},
 {0,4,4,31,14,4,0}
};
#define FONT 144
#define BLANK 180
#define DUST 192
#define RIFT 196
#define BAR 197
#define BEAD 198
#define DOT 199
#define LOGO 200
static const char symbols[]=" <>+/!-*.^v";
static const U texture[][8] = {
 {255,0,8,128,0,0,32,0},{255,0,64,0,4,8,0,0},
 {255,0,0,3,0,32,0,16},{255,0,128,0,0,6,8,0},
 {12,24,48,126,14,28,24,12},{0,0,0,255,0,0,0,0},
 {0,60,126,126,126,126,60,0},{0,0,0,24,24,0,0,0}
};
static U glyph(char c) {
    U i;
    if(c>='A' && c<='Z') return FONT+c-'A';
    if(c>='0' && c<='9') return FONT+26+c-'0';
    for(i=0;symbols[i];i++) if(c==symbols[i]) return BLANK+i;
    return BLANK;
}
static void graphics(void) {
    U data[16],t,y,x,k,s,b;
    const char *logo="LUMENSHA";
    for(t=0;t<sizeof(glyphs)/7;t++){
        for(y=0;y<8;y++) data[y*2]=data[y*2+1]=(y==7?0:glyphs[t][y]<<2);
        set_bkg_data(FONT+t,1,data);
    }
    for(t=0;t<8;t++){
        for(y=0;y<8;y++){
            b=texture[t][y];
            data[y*2]=t<4 && !y ? 0 : b;
            data[y*2+1]=t<4 ? (y?255:0) : b;
        }
        set_bkg_data(DUST+t,1,data);
    }
    for(t=0;t<32;t++){
        for(y=0;y<8;y++){
            k=(y>>1)+((t&2)?4:0);
            s=k<7?glyphs[logo[t>>2]-'A'][k]<<((t>>2)==4?3:2):0;
            if(t&1) s<<=4;
            b=0;
            for(x=0;x<4;x++){ b=(b<<2)|((s&128)?3:0); s<<=1; }
            data[y*2]=b;
            data[y*2+1]=k==6?0:b;
        }
        set_bkg_data(LOGO+t,1,data);
    }
}
static U pixel(char c) { return c=='#'?3:c=='o'?2:c=='+'?1:0; }
static U level;
static void carve(void) {
    U x,y,r,i,a,b,data[16];
    const char *line;
    for(y=0;y<12;y++) for(x=0;x<12;x++){
        for(r=0;r<2;r++){
            line=plates[level][y*2+r]+x*2;
            a=pixel(line[0]); b=pixel(line[1]);
            for(i=r*8;i<r*8+8;i+=2){
                data[i]=((a&1)?240:0)|((b&1)?15:0);
                data[i+1]=((a&2)?240:0)|((b&2)?15:0);
            }
        }
        set_bkg_data(y*12+x,1,data);
    }
}

/* The arrow on each vein changes after each pair of patches. */
static const char veins[3][4][4]={
    {"><>","<>>","<><","><<"},
    {"<><","<>>","><>","><<"},
    {"<><","<<>",">><","><>"}
};
enum { TITLE, PLAY, HELP, TORN, EMPTY, FOUND };
static U state,back,band,hand,cleared[4],crack[4],wax,stars,best,total;
static U tune,tick;
static void note(uint16_t pitch,U volume){
    NR21_REG=0x80;
    NR22_REG=volume;
    NR23_REG=pitch;
    NR24_REG=0x80|(pitch>>8);
}
static void scrape(U rough){
    NR41_REG=0;
    NR42_REG=rough?0xf3:0x71;
    NR43_REG=rough?0x55:0x23;
    NR44_REG=0x80;
}
static void put(U x,U y,U t,U p){
    set_bkg_tile_xy(x,y,t);
    set_bkg_attribute_xy(x,y,p);
}
static void line(U x,U y,const char *s,U p){
    U ids[20],n=0;
    while(*s) ids[n++]=glyph(*s++);
    set_bkg_tiles(x,y,n,1,ids);
    VBK_REG=1; fill_bkg_rect(x,y,n,1,p); VBK_REG=0;
}
static void num(U x,U y,U n,U p){
    put(x,y,FONT+26+n/10,p);
    put(x+1,y,FONT+26+n%10,p);
}
static void clear(void){
    fill_bkg_rect(0,0,20,18,BLANK);
    VBK_REG=1; fill_bkg_rect(0,0,20,18,0); VBK_REG=0;
}
static void rule(U y){
    fill_bkg_rect(0,y,20,1,BAR);
    VBK_REG=1; fill_bkg_rect(0,y,20,1,3); VBK_REG=0;
}
static void full(void){
    U x,y;
    for(y=0;y<12;y++) for(x=0;x<12;x++) put(x+4,y+3,y*12+x,4+level);
    put(2,6,glyph('*'),1); put(16,11,glyph('*'),1);
    put(16,5,DOT,0); put(3,12,DOT,0);
}
static void heading(U x,U y,const char *s,U p){
    U t,k;
    const char *order="LUMENSHA";
    while(*s){
        k=0; while(order[k]!=*s) k++;
        t=LOGO+k*4;
        put(x,y,t,p); put(x+1,y,t+1,p);
        put(x,y+1,t+2,p); put(x+1,y+1,t+3,p);
        x+=2; s++;
    }
}
static void title(void){
    state=TITLE; level=0; carve(); clear();
    full();
    heading(0,1,"LUMEN",0);
    heading(10,1,"SHALE",1);
    line(1,15,"START   MAKE PRINT",1);
    line(1,17,"SELECT  FIELD BOOK",0);
}
static void guide(void){
    back=state; state=HELP; clear();
    line(2,0,"*  FIELD BOOK  *",1);
    rule(1);
    line(1,2,"RUB ALL 4 BANDS",0);
    line(1,3,"A UP     B DOWN",1);
    line(1,5,"RUB AS PROMPTED",0);
    line(1,6,"RIGHT LEFT REPEAT",1);
    line(1,7,"EACH RUB -1 WAX",0);
    line(1,9,"MATCH VEIN FOR +2",1);
    line(1,10,"ELSE +1 PATCH",0);
    line(1,12,"RED TEARS PAPER!",2);
    line(1,13,"RUB OTHER BANDS",0);
    line(1,14,"TO COOL RED ONES",0);
    line(1,15,"DONE BANDS COOL TOO",0);
    rule(16);
    line(2,17,"SELECT   RETURN",1);
}
static U bonus(U i){
    return cleared[i]<6 && veins[level][i][cleared[i]>>1]==(hand?'<':'>');
}
static void hint(void){
    fill_bkg_rect(0,15,20,1,BLANK);
    if(crack[band]) line(1,15,"CRACK! CHANGE BAND",2);
    else {
        line(1,15,hand?"< LEFT":"RIGHT >",1);
        if(cleared[band]==6) line(10,15,"COOL ONLY",0);
        else if(cleared[band]==5) line(10,15,"+1 LAST",0);
        else if(bonus(band)) line(10,15,"+2 VEIN",1);
        else line(10,15,"+1 PATCH",0);
    }
}
static void pointer(U i){
    U y=3+i*3;
    put(0,y,i==band?glyph('*'):BLANK,1);
    put(1,y,crack[i]?RIFT:i==band?glyph('>'):BLANK,crack[i]?2:1);
}
static void label(U i){
    U y=i*3+2,k,hit=bonus(i);
    pointer(i);
    if(crack[i]){
        for(k=0;k<3;k++) put(14,y+k,RIFT,2);
        line(15,y+1,"TEAR!",2);
        line(15,y,"COOL ",2);
        put(19,y,FONT+26+crack[i],2);
    } else {
        fill_bkg_rect(14,y,6,2,BLANK);
        put(14,y+2,BLANK,0);
        if(cleared[i]==6) line(15,y+1,"DONE",4+level);
        else if(cleared[i]==5) line(15,y+1,"LAST!",0);
        else {
            line(15,y,"VEIN",hit?1:3);
            line(15,y+1,veins[level][i][cleared[i]>>1]=='>'?">> +2":"<< +2",hit?1:0);
        }
    }
    for(k=0;k<6;k++) put(14+k,y+2,k<cleared[i]?DOT:BEAD,k<cleared[i]?3:0);
}
static void header(void){
    line(0,0,"1/3  WAX     *",0);
    put(0,0,FONT+27+level,1);
    num(9,0,wax,wax<4?2:1);
    num(14,0,stars,1);
    line(17,0,hand?"<<<":">>>",1);
}
static void surface(void){
    U x,y;
    clear(); header(); rule(1); rule(14);
    for(y=0;y<12;y++) for(x=0;x<12;x++){
        if((x>>1)<cleared[y/3]) put(x+2,y+2,y*12+x,4+level);
        else put(x+2,y+2,DUST+((x*3+y+(y>>1))&3),y%3==0?3:7);
    }
    for(x=0;x<4;x++) label(x);
    hint();
    line(1,17,"A ^  B v  SEL HELP",0);
}
static void start(void){
    U i;
    band=level; hand=level&1; wax=15-level; total=0; state=PLAY;
    for(i=0;i<4;i++) cleared[i]=crack[i]=0;
    surface(); note(1600,0x92);
}
static void finish(void){
    state=FOUND; stars+=wax;
    if(level==2 && stars>best) best=stars;
    clear(); full();
    line(4,0,level==0?"01 TIDE COIL":level==1?"02 STAR FIN":"03 SUN MOTH",1);
    line(1,1,"WAX +    STARS",0);
    num(6,1,wax,1); num(16,1,stars,1);
    if(level<2){
        line(3,15,"START   NEXT",1);
        line(1,17,level?"NEXT CRACKS LAST 2":"SAVE WAX FOR STARS",0);
    } else {
        line(1,15,stars==6?"PERFECT!":"SET FOUND",1);
        line(11,15,"BEST",0); num(16,15,best,1);
        line(2,17,"START  NEW SET",0);
    }
    tick=0; tune=4;
}
static void loss(U torn){
    U i;
    state=torn?TORN:EMPTY; scrape(1);
    if(torn) for(i=0;i<12;i++) put(i+2,3+3*band-(i%3==1),RIFT,2);
    fill_bkg_rect(0,15,20,3,BLANK);
    line(3,15,torn?"PAPER TORN!":"OUT OF WAX!",2);
    line(2,17,"START   RETRY",1);
}
static void rub(void){
    U i,x,y,n,old=cleared[band];
    if(crack[band]){ loss(1); return; }
    n=bonus(band)?2:1;
    if(old+n>6) n=6-old;
    wax--; hand^=1;
    for(i=0;i<4;i++) if(crack[i]) crack[i]--;
    crack[band]=level==2?2:1;
    cleared[band]+=n; total+=n;
    scrape(0);
    note(n==2?1810+band*26:n?1510+band*40:1190,0x93);
    for(x=old*2;x<cleared[band]*2;x++) for(y=band*3;y<band*3+3;y++)
        put(x+2,y+2,y*12+x,4+level);
    if(total==24){ finish(); return; }
    num(9,0,wax,wax<4?2:1);
    line(17,0,hand?"<<<":">>>",1);
    for(i=0;i<4;i++) label(i);
    hint();
    if(!wax) loss(0);
}
static void input(U pressed,U held){
    U prior=band;
    if(state==HELP){
        if(pressed&(J_SELECT|J_START|J_B)){
            state=back;
            if(state==TITLE) title(); else surface();
        }
    } else if(state==TITLE || state==PLAY){
        if(pressed&J_SELECT){ guide(); return; }
        if(state==TITLE){
            if(pressed&J_START){ stars=0; start(); }
            return;
        }
        if(pressed&J_A) band=(band+3)&3;
        else if(pressed&J_B) band=(band+1)&3;
        if(prior!=band){
            pointer(prior); pointer(band); hint();
            note(crack[band]?1120:1580+55*band,0x71);
        }
        if((held&(J_LEFT|J_RIGHT))==(J_LEFT|J_RIGHT)) return;
        if(pressed&(hand?J_LEFT:J_RIGHT)) rub();
        else if(pressed&(J_LEFT|J_RIGHT)) note(750,0x62);
    } else if(pressed&J_START){
        tune=0;
        if(state==FOUND){
            if(++level==3){ level=0; stars=0; }
            carve();
        }
        start();
    }
}
void main(void){
    U prev=0,held;
    DISPLAY_OFF;
    cpu_fast();
    NR52_REG=0x80; NR50_REG=0x77; NR51_REG=0xff;
    set_bkg_palette(0,8,colors);
    graphics(); title();
    SHOW_BKG;
    DISPLAY_ON;
    while(1){
        vsync();
        held=joypad();
        if(held&~prev) input(held&~prev,held);
        prev=held;
        tick++;
        if(tune && !(tick&7)){ note(2010-tune*61,0xb3); tune--; }
        if((state==TITLE || state==FOUND) && !(tick&15)){
            put(2,6,tick&16?DOT:glyph('*'),1);
            put(16,11,tick&16?glyph('*'):DOT,1);
        }
    }
}
