 /*
 * SNAKE TURBO - v1.0
 * Windows Console com UTF-8 + Unicode + Emoji
 *
 * Compile: gcc snake_turbo.c -o snake_turbo.exe
 * Requer: Windows Terminal moderno (recomendado)
 *
 * FEATURES:
 *  - 5 Biomas com cores unicas (Floresta, Oceano, Vulcao, Cosmos, Candy)
 *  - 12 tipos de frutas com poderes especiais
 *  - Poderes: Velocidade, Gelo, Duplo, Fantasma, Fogo, Encolher, Portal, Mega
 *  - Sistema de combo
 *  - Particulas e floats de pontuacao
 *  - Painel lateral detalhado
 *  - Ranking local
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include <math.h>

/* ========================= DIMENSOES ========================= */
#define WIDTH        38
#define HEIGHT       24
#define TOP           3

#define ARENA_LEFT    1
#define ARENA_RIGHT  (ARENA_LEFT + WIDTH*2 + 1)

#define PANEL_X      (ARENA_RIGHT + 3)
#define PANEL_W       26

#define CON_COLS     (PANEL_X + PANEL_W + 2)
#define CON_ROWS      36

/* ========================= JOGO ========================= */
#define FRUIT_COUNT      20   /* frutas simultaneas na tela */
#define FRUIT_TYPES     12   /* tipos de frutas diferentes */
#define MAX_SNAKE      600
#define MAX_RANKING      5
#define RANKING_FILE   "snake_turbo_ranking.txt"
#define MAX_PARTICLES   80
#define MAX_FLOATS      20

#define INITIAL_SPEED  150
#define MIN_SPEED       45
#define LEVEL_STEP     150  /* pontos por nivel */

/* ========================= UNICODE / EMOJI ========================= */

/* Cobra */
#define SYM_HEAD_NORMAL  "\xF0\x9F\x90\x8D"   /* cobra normal */
#define SYM_HEAD_GHOST   "\xF0\x9F\x91\xBB"   /* fantasma */
#define SYM_HEAD_MEGA    "\xF0\x9F\x98\x8E"   /* oculos */
#define SYM_HEAD_FROZEN  "\xF0\x9F\xA5\xB6"   /* gelado */
#define SYM_BODY         "\xE2\x97\x8F"        /* bolinha cheia */
#define SYM_BODY_FAST    "\xE2\x97\x89"        /* bolinha efeito */
#define SYM_TAIL         "\xE2\x97\x8B"        /* bolinha vazia */

/* Frutas */
#define SYM_APPLE       "\xF0\x9F\x8D\x8E"   /* maca          +10 */
#define SYM_GRAPE       "\xF0\x9F\x8D\x87"   /* uva           +20 */
#define SYM_LEMON       "\xF0\x9F\x8D\x8B"   /* limao         +15 */
#define SYM_PEACH       "\xF0\x9F\x8D\x91"   /* pessego       +25 */
#define SYM_BOLT        "\xE2\x9A\xA1"        /* raio  speed   +30 */
#define SYM_ICE         "\xF0\x9F\xA7\x8A"   /* gelo  freeze  +35 */
#define SYM_STAR        "\xF0\x9F\x8C\x9F"   /* estrela duplo +40 */
#define SYM_MUSHROOM    "\xF0\x9F\x8D\x84"   /* cogumelo ghost+30 */
#define SYM_FIRE        "\xF0\x9F\x94\xA5"   /* fogo destroy  +50 */
#define SYM_HEART       "\xE2\x9D\xA4"        /* coracao shrink+20 */
#define SYM_VORTEX      "\xF0\x9F\x8C\x80"   /* vortex teleport+60*/
#define SYM_GEM         "\xF0\x9F\x92\x8E"   /* gema  mega   +100 */

/* HUD */
#define SYM_TROPHY      "\xF0\x9F\x8F\x86"
#define SYM_CROWN       "\xF0\x9F\x91\x91"
#define SYM_PAUSE       "\xE2\x8F\xB8"
#define SYM_SKULL       "\xF0\x9F\x92\x80"
#define SYM_ROBOT       "\xF0\x9F\xA4\x96"
#define SYM_BRAIN       "\xF0\x9F\xA7\xA0"
#define SYM_CTRL        "\xF0\x9F\x8E\xAE"
#define SYM_SPARK       "\xE2\x9C\xA8"
#define SYM_BOOM        "\xF0\x9F\x92\xA5"
#define SYM_SPEED_SLOW  "\xF0\x9F\x90\xA2"
#define SYM_SPEED_MED   "\xF0\x9F\x9A\xB6"
#define SYM_SPEED_FAST  "\xF0\x9F\x9A\x80"
#define SYM_SPEED_INS   "\xE2\x9A\xA1"

/* Bordas */
#define BOX_TL   "\xE2\x94\x8C"
#define BOX_TR   "\xE2\x94\x90"
#define BOX_BL   "\xE2\x94\x94"
#define BOX_BR   "\xE2\x94\x98"
#define BOX_H    "\xE2\x94\x80"
#define BOX_V    "\xE2\x94\x82"
#define BOX_TLH  "\xE2\x95\x94"
#define BOX_TRH  "\xE2\x95\x97"
#define BOX_BLH  "\xE2\x95\x9A"
#define BOX_BRH  "\xE2\x95\x9D"
#define BOX_DH   "\xE2\x95\x90"
#define BOX_DV   "\xE2\x95\x91"
#define BOX_LM   "\xE2\x95\xA0"
#define BOX_RM   "\xE2\x95\xA3"
#define BLOCK    "\xE2\x96\x93"
#define DOT_BG   "\xC2\xB7"
#define BAR_FULL "\xE2\x96\x88"
#define BAR_HALF "\xE2\x96\x91"
#define SYM_PATH "\xC2\xB7"

/* ========================= CORES ========================= */
/* Cores Windows Console */
#define C_RESET     7
#define C_WHITE     15
#define C_YELLOW    14
#define C_GREEN     10
#define C_CYAN      11
#define C_RED       12
#define C_MAGENTA   13
#define C_BLUE       9
#define C_DGRAY      8
#define C_DGREEN     2
#define C_DCYAN      3
#define C_DRED       4
#define C_DBLUE      1
#define C_DMAGENTA   5
#define C_BROWN      6
#define C_ORANGE    (C_RED|FOREGROUND_INTENSITY)

/* Cores por bioma (indice 0..4) */
/* Cada bioma: {cor_borda, cor_corpo_cabeca, cor_corpo_meio, cor_corpo_cauda, cor_fundo_char, cor_acento} */
typedef struct {
    const char *name;
    const char *icon;
    int  border_color;
    int  head_color;
    int  body_color;
    int  tail_color;
    int  bg_char_color;
    int  accent_color;
    char bg_char[8];
} Biome;

static const Biome BIOMES[5] = {
    {"FLORESTA", "\xF0\x9F\x8C\xBF", C_DGREEN,   C_GREEN,   C_DGREEN,  C_DGRAY,  C_DGREEN,  C_GREEN,   DOT_BG},
    {"OCEANO",   "\xF0\x9F\x8C\x8A", C_DCYAN,    C_CYAN,    C_DCYAN,   C_DBLUE,  C_DCYAN,   C_CYAN,    DOT_BG},
    {"VULCAO",   "\xF0\x9F\x8C\x8B", C_DRED,     C_RED,     C_DRED,    C_BROWN,  C_DRED,    C_RED,     DOT_BG},
    {"COSMOS",   "\xF0\x9F\x8C\x8C", C_DMAGENTA, C_MAGENTA, C_DMAGENTA,C_DBLUE,  C_DBLUE,   C_MAGENTA, DOT_BG},
    {"CANDY",    "\xF0\x9F\x8D\xAC", C_MAGENTA,  C_RED,     C_MAGENTA, C_DRED,   C_DMAGENTA,C_YELLOW,  DOT_BG},
};

/* ========================= TIPOS ========================= */
typedef struct { int x, y; } Segment;

typedef enum {
    POWER_NONE=0, POWER_SPEED, POWER_FREEZE, POWER_DOUBLE,
    POWER_GHOST, POWER_DESTROY, POWER_SHRINK, POWER_TELEPORT, POWER_MEGA
} PowerType;

typedef struct {
    int x, y;
    const char *symbol;
    const char *name;
    int pts;
    int color;
    int rarity;      /* 1=comum 2=incomum 3=raro 4=lendario */
    PowerType power;
    int pulse;       /* animacao */
    int alive;
} Fruit;

typedef struct {
    float x, y;
    float vx, vy;
    int color;
    int life;        /* frames restantes */
    char ch[4];
} Particle;

typedef struct {
    float x, y;
    float vy;
    char text[16];
    int color;
    int life;
} FloatText;

typedef struct {
    char name[32];
    int  score;
} RankEntry;

typedef enum {
    STATE_MENU=0, STATE_PLAYING, STATE_GAMEOVER, STATE_RANKING, STATE_EXIT
} GameState;

/* ========================= GLOBAIS ========================= */
HANDLE hConsole;

Segment    snake[MAX_SNAKE];
int        snakeLen = 0;
int        dir_x = 1, dir_y = 0;
int        next_dx = 1, next_dy = 0;

Fruit      fruits[FRUIT_COUNT];
Particle   particles[MAX_PARTICLES];
FloatText  floats_arr[MAX_FLOATS];

RankEntry  ranking[MAX_RANKING];

int score       = 0;
int bestScore   = 0;
int level       = 1;
int biomeIdx    = 0;
int combo       = 1;
int comboTimer  = 0;
int fruitsEaten = 0;
int gameRunning = 0;
int paused      = 0;

PowerType  powerActive   = POWER_NONE;
int        powerTimer    = 0;   /* frames restantes */
int        powerDuration = 0;   /* duracao total em frames */
int        frozen        = 0;
int        frozenTimer   = 0;

int speedMs     = INITIAL_SPEED;
int frameCount  = 0;

GameState  gameState = STATE_MENU;
int        menuIndex = 0;

/* Ultimo estado do painel para redraw seletivo */
static int lastScore=-1, lastLevel=-1, lastCombo=-1, lastLen=-1, lastPower=-1;

/* ========================= CONSOLE ========================= */
void gotoxy(int x, int y){
    COORD c={(SHORT)x,(SHORT)y};
    SetConsoleCursorPosition(hConsole,c);
}
void set_color(int c){ SetConsoleTextAttribute(hConsole,c); }
void hide_cursor(void){ CONSOLE_CURSOR_INFO ci={1,FALSE}; SetConsoleCursorInfo(hConsole,&ci); }
void show_cursor(void){ CONSOLE_CURSOR_INFO ci={20,TRUE};  SetConsoleCursorInfo(hConsole,&ci); }
void clrscr(void){ system("cls"); }

void write_at(int x,int y,int color,const char *text){
    gotoxy(x,y); set_color(color); printf("%s",text); set_color(C_RESET); fflush(stdout);
}
void fill_spaces(int x,int y,int n){
    gotoxy(x,y); for(int i=0;i<n;i++) putchar(' '); fflush(stdout);
}

static int arena_col(int lx){ return ARENA_LEFT+1+(lx-1)*2; }

/* ========================= CAIXAS ========================= */
void draw_box_single(int l,int t,int r,int b,int color){
    set_color(color);
    gotoxy(l,t); printf("%s",BOX_TL);
    for(int x=l+1;x<r;x++) printf("%s",BOX_H);
    printf("%s",BOX_TR);
    for(int y=t+1;y<b;y++){gotoxy(l,y);printf("%s",BOX_V);gotoxy(r,y);printf("%s",BOX_V);}
    gotoxy(l,b); printf("%s",BOX_BL);
    for(int x=l+1;x<r;x++) printf("%s",BOX_H);
    printf("%s",BOX_BR);
    set_color(C_RESET); fflush(stdout);
}
void draw_box_double(int l,int t,int r,int b,int color){
    set_color(color);
    gotoxy(l,t); printf("%s",BOX_TLH);
    for(int x=l+1;x<r;x++) printf("%s",BOX_DH);
    printf("%s",BOX_TRH);
    for(int y=t+1;y<b;y++){gotoxy(l,y);printf("%s",BOX_DV);gotoxy(r,y);printf("%s",BOX_DV);}
    gotoxy(l,b); printf("%s",BOX_BLH);
    for(int x=l+1;x<r;x++) printf("%s",BOX_DH);
    printf("%s",BOX_BRH);
    set_color(C_RESET); fflush(stdout);
}
void draw_sep(int l,int y,int r,int color){
    set_color(color);
    gotoxy(l,y); printf("%s",BOX_LM);
    for(int x=l+1;x<r;x++) printf("%s",BOX_DH);
    printf("%s",BOX_RM);
    set_color(C_RESET); fflush(stdout);
}
void print_centered(int l,int r,int y,int color,const char *text){
    int w=r-l-1, tl=(int)strlen(text), x=l+1+(w-tl)/2;
    if(x<l+1)x=l+1;
    write_at(x,y,color,text);
}

/* ========================= RANKING ========================= */
void load_ranking(int *count){
    FILE *f=fopen(RANKING_FILE,"r"); *count=0;
    if(!f)return;
    while(*count<MAX_RANKING &&
          fscanf(f,"%31[^;];%d\n",ranking[*count].name,&ranking[*count].score)==2)
        (*count)++;
    fclose(f);
}
void save_ranking(int count){
    FILE *f=fopen(RANKING_FILE,"w"); if(!f)return;
    for(int i=0;i<count;i++) fprintf(f,"%s;%d\n",ranking[i].name,ranking[i].score);
    fclose(f);
}
int get_best_score(void){
    int count=0; load_ranking(&count); return count?ranking[0].score:0;
}
void insert_ranking(const char *name,int sc){
    int count=0; load_ranking(&count);
    if(count<MAX_RANKING){
        strncpy(ranking[count].name,name,31); ranking[count].score=sc; count++;
    } else if(sc>ranking[count-1].score){
        strncpy(ranking[count-1].name,name,31); ranking[count-1].score=sc;
    } else return;
    for(int i=0;i<count-1;i++)
        for(int j=i+1;j<count;j++)
            if(ranking[j].score>ranking[i].score){
                RankEntry t=ranking[i];ranking[i]=ranking[j];ranking[j]=t;
            }
    if(count>MAX_RANKING)count=MAX_RANKING;
    save_ranking(count);
}

/* ========================= UTIL ========================= */
int is_on_snake(int x,int y){
    for(int i=0;i<snakeLen;i++) if(snake[i].x==x&&snake[i].y==y) return 1;
    return 0;
}
int fruit_at(int x,int y){
    for(int i=0;i<FRUIT_COUNT;i++) if(fruits[i].alive&&fruits[i].x==x&&fruits[i].y==y) return i;
    return -1;
}

/* ========================= FRUTAS ========================= */
typedef struct {
    const char *symbol;
    const char *name;
    int pts, color, rarity;
    PowerType power;
} FruitDef;

static const FruitDef FRUIT_DEFS[FRUIT_TYPES] = {
    {SYM_APPLE,    "Maca",      10, C_RED,     1, POWER_NONE},
    {SYM_GRAPE,    "Uva",       20, C_MAGENTA, 1, POWER_NONE},
    {SYM_LEMON,    "Limao",     15, C_YELLOW,  1, POWER_NONE},
    {SYM_PEACH,    "Pessego",   25, C_BROWN,   1, POWER_NONE},
    {SYM_BOLT,     "Raio",      30, C_YELLOW,  2, POWER_SPEED},
    {SYM_ICE,      "Gelo",      35, C_CYAN,    2, POWER_FREEZE},
    {SYM_STAR,     "Estrela",   40, C_YELLOW,  2, POWER_DOUBLE},
    {SYM_MUSHROOM, "Cogumelo",  30, C_RED,     2, POWER_GHOST},
    {SYM_FIRE,     "Fogo",      50, C_RED,     3, POWER_DESTROY},
    {SYM_HEART,    "Coracao",   20, C_MAGENTA, 3, POWER_SHRINK},
    {SYM_VORTEX,   "Portal",    60, C_DMAGENTA,3, POWER_TELEPORT},
    {SYM_GEM,      "Gema",     100, C_CYAN,    4, POWER_MEGA},
};

void spawn_fruit(int idx){
    int x,y,tries=0,ok;
    do {
        ok=1;
        x=rand()%(WIDTH-2)+2;
        y=rand()%(HEIGHT-TOP-2)+TOP+1;
        if(is_on_snake(x,y)){ok=0;continue;}
        if(fruit_at(x,y)>=0){ok=0;continue;}
        tries++;
    } while(!ok&&tries<300);
    if(tries>=300)return;

    /* sorteia tipo pela raridade */
    int pool[64],plen=0;
    for(int i=0;i<FRUIT_TYPES;i++){
        int w=FRUIT_DEFS[i].rarity==1?6:FRUIT_DEFS[i].rarity==2?3:FRUIT_DEFS[i].rarity==3?2:1;
        for(int k=0;k<w&&plen<64;k++) pool[plen++]=i;
    }
    int fi=pool[rand()%plen];
    fruits[idx].x=x; fruits[idx].y=y;
    fruits[idx].symbol=FRUIT_DEFS[fi].symbol;
    fruits[idx].name  =FRUIT_DEFS[fi].name;
    fruits[idx].pts   =FRUIT_DEFS[fi].pts;
    fruits[idx].color =FRUIT_DEFS[fi].color;
    fruits[idx].rarity=FRUIT_DEFS[fi].rarity;
    fruits[idx].power =FRUIT_DEFS[fi].power;
    fruits[idx].pulse =0;
    fruits[idx].alive =1;
}

void draw_fruit(int i){
    if(!fruits[i].alive)return;
    int col=arena_col(fruits[i].x);
    gotoxy(col,fruits[i].y);
    /* pisca frutas raras */
    if(fruits[i].rarity>=3 && (frameCount/8)%2==0)
        set_color(C_WHITE);
    else
        set_color(fruits[i].color);
    printf("%s",fruits[i].symbol);
    set_color(C_RESET); fflush(stdout);
}

void erase_fruit(int i){
    if(!fruits[i].alive)return;
    int col=arena_col(fruits[i].x);
    gotoxy(col,fruits[i].y);
    set_color(BIOMES[biomeIdx].bg_char_color);
    if((fruits[i].x+fruits[i].y)%4==0) printf("%s ",DOT_BG);
    else printf("  ");
    set_color(C_RESET); fflush(stdout);
}

/* ========================= PARTICULAS ========================= */
void add_particles(int x,int y,int color,int count){
    char chars[4][4]={"*","+",".","`"};
    for(int i=0;i<MAX_PARTICLES;i++){
        if(particles[i].life>0)continue;
        if(count<=0)break;
        float a=(float)(rand()%628)/100.0f;
        float s=0.3f+(float)(rand()%30)/10.0f;
        particles[i].x=(float)(arena_col(x));
        particles[i].y=(float)y;
        particles[i].vx=cosf(a)*s;
        particles[i].vy=sinf(a)*s*0.5f;
        particles[i].color=color;
        particles[i].life=8+rand()%10;
        strcpy(particles[i].ch,chars[rand()%4]);
        count--;
    }
}

void add_float(int x,int y,const char *text,int color){
    for(int i=0;i<MAX_FLOATS;i++){
        if(floats_arr[i].life>0)continue;
        floats_arr[i].x=(float)(arena_col(x));
        floats_arr[i].y=(float)y;
        floats_arr[i].vy=-0.4f;
        strncpy(floats_arr[i].text,text,15);
        floats_arr[i].color=color;
        floats_arr[i].life=18;
        break;
    }
}

void update_particles(void){
    for(int i=0;i<MAX_PARTICLES;i++){
        if(particles[i].life<=0)continue;
        /* apaga posicao atual */
        gotoxy((int)particles[i].x,(int)particles[i].y);
        set_color(C_DGRAY); printf(" "); set_color(C_RESET);
        particles[i].x+=particles[i].vx;
        particles[i].y+=particles[i].vy;
        particles[i].vy+=0.08f;
        particles[i].life--;
        int px=(int)particles[i].x, py=(int)particles[i].y;
        if(px>=ARENA_LEFT+1&&px<ARENA_RIGHT&&py>TOP&&py<HEIGHT&&particles[i].life>0){
            gotoxy(px,py);
            set_color(particles[i].life>4?particles[i].color:C_DGRAY);
            printf("%s",particles[i].ch);
            set_color(C_RESET);
        }
    }
    for(int i=0;i<MAX_FLOATS;i++){
        if(floats_arr[i].life<=0)continue;
        gotoxy((int)floats_arr[i].x,(int)floats_arr[i].y);
        set_color(C_DGRAY); printf("      "); set_color(C_RESET);
        floats_arr[i].y+=floats_arr[i].vy;
        floats_arr[i].life--;
        int fy=(int)floats_arr[i].y;
        if(fy>TOP&&fy<HEIGHT&&floats_arr[i].life>0){
            gotoxy((int)floats_arr[i].x,fy);
            set_color(floats_arr[i].color);
            printf("%s",floats_arr[i].text);
            set_color(C_RESET);
        }
    }
    fflush(stdout);
}

/* ========================= FUNDO DA ARENA ========================= */
void draw_arena_border(void){
    const Biome *b=&BIOMES[biomeIdx];
    set_color(b->border_color);
    gotoxy(ARENA_LEFT,TOP);
    printf("%s",BOX_TL);
    for(int x=0;x<WIDTH*2;x++) printf("%s",BOX_H);
    printf("%s",BOX_TR);
    for(int y=TOP+1;y<HEIGHT;y++){
        gotoxy(ARENA_LEFT,y);   printf("%s",BLOCK);
        gotoxy(ARENA_RIGHT,y);  printf("%s",BLOCK);
    }
    gotoxy(ARENA_LEFT,HEIGHT);
    printf("%s",BOX_BL);
    for(int x=0;x<WIDTH*2;x++) printf("%s",BOX_H);
    printf("%s",BOX_BR);
    set_color(C_RESET); fflush(stdout);
}

void draw_arena_bg(void){
    const Biome *b=&BIOMES[biomeIdx];
    for(int y=TOP+1;y<HEIGHT;y++){
        gotoxy(ARENA_LEFT+1,y);
        set_color(b->bg_char_color);
        for(int x=0;x<WIDTH;x++){
            if((x+y)%4==0) printf("%s ",DOT_BG);
            else printf("  ");
        }
    }
    set_color(C_RESET); fflush(stdout);
}

void erase_cell(int x,int y){
    int col=arena_col(x);
    gotoxy(col,y);
    set_color(BIOMES[biomeIdx].bg_char_color);
    if((x+y)%4==0) printf("%s ",DOT_BG);
    else printf("  ");
    set_color(C_RESET); fflush(stdout);
}

/* ========================= COBRA ========================= */
const char *get_head_sym(void){
    if(powerActive==POWER_GHOST||powerActive==POWER_MEGA) return SYM_HEAD_GHOST;
    if(frozen) return SYM_HEAD_FROZEN;
    return SYM_HEAD_NORMAL;
}

void draw_head(int x,int y){
    gotoxy(arena_col(x),y);
    set_color(BIOMES[biomeIdx].head_color);
    printf("%s",get_head_sym());
    set_color(C_RESET); fflush(stdout);
}

void draw_body_seg(int x,int y,int i){
    gotoxy(arena_col(x),y);
    int bc=(i%2==0)?BIOMES[biomeIdx].body_color:BIOMES[biomeIdx].tail_color;
    set_color(bc);
    printf("%s",(speedMs<80)?SYM_BODY_FAST:SYM_BODY);
    set_color(C_RESET); fflush(stdout);
}

void draw_tail(int x,int y){
    gotoxy(arena_col(x),y);
    set_color(BIOMES[biomeIdx].tail_color);
    printf("%s",SYM_TAIL);
    set_color(C_RESET); fflush(stdout);
}

/* ========================= PODERES ========================= */
typedef struct {
    const char *label;
    int color;
    int duration_frames; /* a ~10fps */
} PowerInfo;

static const PowerInfo POWER_INFO[9]={
    {"---",          C_DGRAY,   0},
    {"VELOCIDADE !", C_YELLOW,  50},
    {"CONGELADO  ~", C_CYAN,    60},
    {"DUPLO     x2", C_YELLOW,  80},
    {"FANTASMA   ^", C_MAGENTA, 60},
    {"DESTRUIR  ##", C_RED,     40},
    {"ENCOLHER  <>", C_MAGENTA,  0},
    {"PORTAL    <>", C_DMAGENTA, 0},
    {"MEGA PODER!!!", C_CYAN,  100},
};

void deactivate_power(void){
    if(powerActive==POWER_SPEED||powerActive==POWER_MEGA) speedMs=INITIAL_SPEED-level*8;
    if(speedMs<MIN_SPEED)speedMs=MIN_SPEED;
    if(powerActive==POWER_FREEZE){frozen=0;}
    powerActive=POWER_NONE;
    powerTimer=0; powerDuration=0;
    lastPower=-1;
}

void activate_power(PowerType p,int x,int y){
    /* cancela o anterior */
    if(powerActive!=POWER_NONE) deactivate_power();
    powerActive=p;
    powerDuration=POWER_INFO[p].duration_frames;
    powerTimer=powerDuration;

    char msgbuf[32];
    snprintf(msgbuf,sizeof(msgbuf),"%s",POWER_INFO[p].label);
    add_float(x,y,msgbuf,POWER_INFO[p].color);
    add_particles(x,y,POWER_INFO[p].color,12);

    if(p==POWER_SPEED){
        speedMs=INITIAL_SPEED/3;
        if(speedMs<MIN_SPEED)speedMs=MIN_SPEED;
    }
    if(p==POWER_FREEZE){frozen=1;frozenTimer=powerDuration;}
    if(p==POWER_SHRINK){
        if(snakeLen>4){
            int cut=snakeLen/2;
            for(int i=cut;i<snakeLen;i++) erase_cell(snake[i].x,snake[i].y);
            snakeLen=cut;
        }
        powerActive=POWER_NONE; powerDuration=0; powerTimer=0;
        return;
    }
    if(p==POWER_TELEPORT){
        int nx,ny,tries=0;
        do{nx=rand()%(WIDTH-2)+2;ny=rand()%(HEIGHT-TOP-2)+TOP+1;tries++;}
        while(tries<200&&is_on_snake(nx,ny));
        erase_cell(snake[0].x,snake[0].y);
        add_particles(snake[0].x,snake[0].y,C_DMAGENTA,15);
        snake[0].x=nx; snake[0].y=ny;
        add_particles(nx,ny,C_MAGENTA,15);
        add_float(nx,ny,"TELE!",C_MAGENTA);
        powerActive=POWER_NONE; powerDuration=0; powerTimer=0;
        return;
    }
    if(p==POWER_MEGA){
        speedMs=INITIAL_SPEED/2;
        if(speedMs<MIN_SPEED)speedMs=MIN_SPEED;
    }
    lastPower=-1;
}

/* ========================= PAINEL LATERAL ========================= */
void draw_panel_frame(void){
    int L=PANEL_X, R=PANEL_X+PANEL_W;
    draw_box_double(L,TOP,R,HEIGHT,C_DCYAN);

    /* Titulo */
    char title[48];
    snprintf(title,sizeof(title),"%s SNAKE TURBO",BIOMES[biomeIdx].icon);
    print_centered(L,R,TOP+1,C_YELLOW,title);
    draw_sep(L,TOP+2,R,C_DCYAN);

    write_at(L+2,TOP+3, C_DGRAY,"SCORE");
    write_at(L+2,TOP+5, C_DGRAY,"NIVEL / BIOMA");
    write_at(L+2,TOP+7, C_DGRAY,"VELOCIDADE");
    write_at(L+2,TOP+9, C_DGRAY,"RECORDE");
    draw_sep(L,TOP+11,R,C_DCYAN);

    write_at(L+2,TOP+12,C_DGRAY,"COBRA / COMBO");
    draw_sep(L,TOP+14,R,C_DCYAN);

    write_at(L+2,TOP+15,C_DGRAY,"PODER ATIVO");
    draw_sep(L,TOP+18,R,C_DCYAN);

    write_at(L+2,TOP+19,C_DGRAY,"CONTROLES");
    write_at(L+2,TOP+20,C_DGRAY,"WASD / Setas - mover");
    write_at(L+2,TOP+21,C_DGRAY,"P - pausar");
    write_at(L+2,TOP+22,C_DGRAY,"R - ranking");
    write_at(L+2,TOP+23,C_DGRAY,"ESC - sair");
    draw_sep(L,TOP+24,R,C_DCYAN);

    write_at(L+2,TOP+25,C_DGRAY,"FRUTAS ESPECIAIS");
    write_at(L+2,TOP+26,C_DGRAY,SYM_BOLT "Vel  " SYM_ICE "Gelo " SYM_STAR "Duplo");
    write_at(L+2,TOP+27,C_DGRAY,SYM_MUSHROOM "Ghost" SYM_FIRE "Fogo " SYM_HEART "Shrink");
    write_at(L+2,TOP+28,C_DGRAY,SYM_VORTEX "Tel  " SYM_GEM "MEGA!");
}

const char *speed_sym(void){
    if(speedMs>120)return SYM_SPEED_SLOW;
    if(speedMs>90) return SYM_SPEED_MED;
    if(speedMs>65) return SYM_SPEED_FAST;
    return SYM_SPEED_INS;
}
const char *speed_label(void){
    if(speedMs>120)return "LENTO  ";
    if(speedMs>90) return "NORMAL ";
    if(speedMs>65) return "RAPIDO ";
    return "INSANO!";
}

void draw_progress_bar(int x,int y,int w,int val,int maxval){
    if(maxval<=0)maxval=1;
    int filled=(val*w)/maxval; if(filled>w)filled=w;
    gotoxy(x,y);
    set_color(C_GREEN);
    for(int i=0;i<filled;i++) printf("%s",BAR_FULL);
    set_color(C_DGRAY);
    for(int i=filled;i<w;i++) printf("%s",BAR_HALF);
    set_color(C_RESET); fflush(stdout);
}

void update_panel(void){
    int L=PANEL_X;
    char buf[48];

    if(lastScore!=score){
        snprintf(buf,sizeof(buf),"%06d",score);
        write_at(L+2,TOP+4,C_WHITE,buf);
        lastScore=score;
    }
    if(lastLevel!=level){
        snprintf(buf,sizeof(buf),"%-2d  %s %s",level,BIOMES[biomeIdx].icon,BIOMES[biomeIdx].name);
        write_at(L+2,TOP+6,BIOMES[biomeIdx].accent_color,buf);
        lastLevel=level;
    }
    /* barra de progresso nivel */
    {
        int base=(level-1)*LEVEL_STEP, nxt=level*LEVEL_STEP;
        draw_progress_bar(L+2,TOP+7,PANEL_W-3,score-base,nxt-base);
    }
    {
        snprintf(buf,sizeof(buf),"%s %s",speed_sym(),speed_label());
        write_at(L+2,TOP+8,C_RED,buf);
    }
    {
        int rec=get_best_score();
        snprintf(buf,sizeof(buf),"%06d %s",rec,(score>=rec&&score>0)?SYM_CROWN:"");
        write_at(L+2,TOP+10,(score>=rec&&score>0)?C_YELLOW:C_DGRAY,buf);
    }
    if(lastLen!=snakeLen||lastCombo!=combo){
        snprintf(buf,sizeof(buf),"Tam:%-3d  Combo:x%d   ",snakeLen,combo);
        write_at(L+2,TOP+13,(combo>=3)?C_RED:C_WHITE,buf);
        lastLen=snakeLen; lastCombo=combo;
    }
    if(lastPower!=(int)powerActive){
        if(powerActive!=POWER_NONE){
            write_at(L+2,TOP+16,POWER_INFO[powerActive].color,POWER_INFO[powerActive].label);
            fill_spaces(L+2+14,TOP+16,8);
        } else {
            write_at(L+2,TOP+16,C_DGRAY,"---             ");
        }
        lastPower=(int)powerActive;
    }
    /* barra do poder */
    if(powerActive!=POWER_NONE&&powerDuration>0){
        draw_progress_bar(L+2,TOP+17,PANEL_W-3,powerTimer,powerDuration);
    } else {
        gotoxy(L+2,TOP+17);
        set_color(C_DGRAY);
        for(int i=0;i<PANEL_W-3;i++) printf("%s",BAR_HALF);
        set_color(C_RESET); fflush(stdout);
    }
    if(paused){
        write_at(L+2,TOP+29,C_YELLOW,SYM_PAUSE " PAUSADO            ");
    } else {
        fill_spaces(L+2,TOP+29,PANEL_W-3);
    }
    if(frozen){
        write_at(L+2,TOP+30,C_CYAN,"** CONGELADO **     ");
    } else {
        fill_spaces(L+2,TOP+30,PANEL_W-3);
    }
}

/* ========================= TITULO HUD SUPERIOR ========================= */
void draw_top_hud(void){
    /* linha titulo no topo */
    set_color(C_YELLOW);
    gotoxy(ARENA_LEFT,TOP-2);
    printf("%s SNAKE TURBO  Frutas: %d  %s",
        BIOMES[biomeIdx].icon, fruitsEaten, BIOMES[biomeIdx].icon);
    set_color(C_RESET);
    gotoxy(ARENA_LEFT,TOP-1);
    set_color(BIOMES[biomeIdx].border_color);
    for(int i=0;i<WIDTH*2+2;i++) printf("%s",BOX_H);
    set_color(C_RESET);
    fflush(stdout);
}

/* ========================= INIT JOGO ========================= */
void init_game(void){
    snakeLen=3;
    snake[0].x=WIDTH/2;   snake[0].y=(TOP+HEIGHT)/2;
    snake[1].x=WIDTH/2-1; snake[1].y=(TOP+HEIGHT)/2;
    snake[2].x=WIDTH/2-2; snake[2].y=(TOP+HEIGHT)/2;
    dir_x=1;dir_y=0;next_dx=1;next_dy=0;

    score=0; level=1; biomeIdx=0;
    combo=1; comboTimer=0; fruitsEaten=0;
    speedMs=INITIAL_SPEED;
    frameCount=0;
    paused=0; gameRunning=1;
    powerActive=POWER_NONE; powerTimer=0; powerDuration=0;
    frozen=0; frozenTimer=0;

    memset(particles,0,sizeof(particles));
    memset(floats_arr,0,sizeof(floats_arr));

    lastScore=-1;lastLevel=-1;lastCombo=-1;lastLen=-1;lastPower=-1;

    for(int i=0;i<FRUIT_COUNT;i++){fruits[i].alive=0; spawn_fruit(i);}

    bestScore=get_best_score();

    clrscr();
    draw_arena_border();
    draw_arena_bg();
    draw_top_hud();
    draw_panel_frame();
    update_panel();

    /* desenha frutas iniciais */
    for(int i=0;i<FRUIT_COUNT;i++) draw_fruit(i);

    /* desenha cobra inicial */
    draw_head(snake[0].x,snake[0].y);
    for(int i=1;i<snakeLen-1;i++) draw_body_seg(snake[i].x,snake[i].y,i);
    draw_tail(snake[snakeLen-1].x,snake[snakeLen-1].y);
}

/* ========================= GAME OVER ========================= */
void show_gameover(void){
    /* flash */
    for(int f=0;f<4;f++){
        set_color((f%2==0)?C_RED:C_WHITE);
        gotoxy(ARENA_LEFT+WIDTH/2-4,TOP+HEIGHT/2-2);
        printf("%s GAME OVER %s",SYM_SKULL,SYM_SKULL);
        fflush(stdout);
        Sleep(180);
    }
    /* caixa central */
    int bx=ARENA_LEFT+WIDTH/2-8, by=TOP+HEIGHT/2-4;
    draw_box_single(bx,by,bx+20,by+8,C_RED);
    write_at(bx+1,by+1,C_WHITE,"                    ");
    char buf[48];
    snprintf(buf,sizeof(buf),"  %s GAME OVER %s  ",SYM_SKULL,SYM_SKULL);
    write_at(bx+1,by+2,C_RED,buf);
    snprintf(buf,sizeof(buf),"  Score: %06d     ",score);
    write_at(bx+1,by+3,C_WHITE,buf);
    snprintf(buf,sizeof(buf),"  Nivel: %-2d Frutas:%-2d",level,fruitsEaten);
    write_at(bx+1,by+4,C_DGRAY,buf);
    if(score>=bestScore&&score>0)
        write_at(bx+1,by+5,C_YELLOW,"  " SYM_CROWN " NOVO RECORDE! " SYM_CROWN "  ");
    write_at(bx+1,by+6,C_DGRAY,"  ENTER=jogar R=rank");
    write_at(bx+1,by+7,C_DGRAY,"  ESC=sair           ");
    fflush(stdout);
}

/* ========================= MENU ========================= */
void draw_menu(void){
    clrscr();
    int cx=CON_COLS/2, cy=CON_ROWS/2;
    draw_box_double(cx-16,cy-10,cx+16,cy+10,C_CYAN);

    /* titulo */
    write_at(cx-7,cy-8,C_YELLOW,"\xF0\x9F\x90\x8D SNAKE TURBO");
    write_at(cx-7,cy-7,C_DGRAY,"   versao 1.0");
    draw_sep(cx-16,cy-6,cx+16,C_DCYAN);

    /* opcoes */
    const char *opts[]={"  JOGAR","  RANKING","  SAIR"};
    int colors[]={C_GREEN,C_CYAN,C_RED};
    for(int i=0;i<3;i++){
        if(i==menuIndex){
            write_at(cx-8,cy-4+i*2,C_YELLOW,"> ");
            write_at(cx-6,cy-4+i*2,C_WHITE,opts[i]);
        } else {
            write_at(cx-8,cy-4+i*2,colors[i],opts[i]);
        }
    }

    draw_sep(cx-16,cy+4,cx+16,C_DCYAN);
    write_at(cx-10,cy+5,C_DGRAY,"WASD/setas - mover");
    write_at(cx-10,cy+6,C_DGRAY,"ENTER - confirmar");
    draw_sep(cx-16,cy+8,cx+16,C_DCYAN);

    /* legenda frutas */
    write_at(cx-10,cy+9,C_DGRAY,"Frutas especiais:");
    write_at(cx-12,cy+10,C_YELLOW,SYM_BOLT"Vel ");
    write_at(cx-8, cy+10,C_CYAN,  SYM_ICE"Gel ");
    write_at(cx-4, cy+10,C_YELLOW,SYM_STAR"Dup");
    write_at(cx-12,cy+11,C_MAGENTA,SYM_MUSHROOM"Gho ");
    write_at(cx-8, cy+11,C_RED,   SYM_FIRE"Fog ");
    write_at(cx-4, cy+11,C_MAGENTA,SYM_HEART"Shr");
    write_at(cx-12,cy+12,C_DMAGENTA,SYM_VORTEX"Tel ");
    write_at(cx-8, cy+12,C_CYAN,  SYM_GEM"MEGA!");
    fflush(stdout);
}

void draw_ranking_screen(void){
    clrscr();
    int cx=CON_COLS/2, cy=8;
    draw_box_double(cx-14,cy-2,cx+14,cy+MAX_RANKING+4,C_YELLOW);
    char buf[48];
    snprintf(buf,sizeof(buf),"%s RANKING %s",SYM_TROPHY,SYM_TROPHY);
    print_centered(cx-14,cx+14,cy-1,C_YELLOW,buf);
    draw_sep(cx-14,cy,cx+14,C_YELLOW);
    int count=0; load_ranking(&count);
    for(int i=0;i<MAX_RANKING;i++){
        if(i<count){
            snprintf(buf,sizeof(buf)," %d. %-14s %06d",i+1,ranking[i].name,ranking[i].score);
            write_at(cx-13,cy+1+i,i==0?C_YELLOW:C_WHITE,buf);
        } else {
            snprintf(buf,sizeof(buf)," %d. ---             ------",i+1);
            write_at(cx-13,cy+1+i,C_DGRAY,buf);
        }
    }
    draw_sep(cx-14,cy+MAX_RANKING+1,cx+14,C_YELLOW);
    write_at(cx-10,cy+MAX_RANKING+2,C_DGRAY,"Pressione qualquer tecla...");
    fflush(stdout);
}

/* ========================= INPUT NOME ========================= */
void input_name(char *out,int maxlen){
    show_cursor();
    int cx=CON_COLS/2;
    gotoxy(cx-10,CON_ROWS/2+4);
    set_color(C_WHITE);
    printf("Seu nome: ");
    set_color(C_YELLOW);
    memset(out,0,maxlen);
    int i=0;
    while(1){
        int c=_getch();
        if(c=='\r'||c=='\n'){break;}
        if((c==8||c==127)&&i>0){i--;out[i]=0;putchar('\b');putchar(' ');putchar('\b');}
        else if(c>=32&&c<127&&i<maxlen-1){out[i++]=c;putchar(c);}
        fflush(stdout);
    }
    if(i==0){strcpy(out,"Jogador");}
    hide_cursor();
    set_color(C_RESET);
}

/* ========================= UPDATE JOGO ========================= */
void update_game(void){
    frameCount++;

    /* poder timer */
    if(powerActive!=POWER_NONE&&powerDuration>0){
        powerTimer--;
        if(powerTimer<=0) deactivate_power();
    }
    if(frozen){
        frozenTimer--;
        if(frozenTimer<=0){frozen=0;if(powerActive==POWER_FREEZE)deactivate_power();}
        return; /* cobra nao se move */
    }

    /* combo timeout */
    if(comboTimer>0){comboTimer--;} else {combo=1;}

    dir_x=next_dx; dir_y=next_dy;
    int hx=snake[0].x+dir_x;
    int hy=snake[0].y+dir_y;

    /* colisao parede */
    int ghost=(powerActive==POWER_GHOST||powerActive==POWER_MEGA);
    if(hx<1||hx>WIDTH||hy<=TOP||hy>=HEIGHT){
        if(ghost){
            /* atravessa parede */
            if(hx<1)hx=WIDTH; else if(hx>WIDTH)hx=1;
            if(hy<=TOP)hy=HEIGHT-1; else if(hy>=HEIGHT)hy=TOP+1;
        } else {
            gameRunning=0; return;
        }
    }

    /* colisao corpo */
    if(!ghost){
        for(int i=1;i<snakeLen;i++){
            if(snake[i].x==hx&&snake[i].y==hy){gameRunning=0;return;}
        }
    }

    /* apaga cauda */
    int oldtail_x=snake[snakeLen-1].x;
    int oldtail_y=snake[snakeLen-1].y;

    /* move cobra */
    for(int i=snakeLen-1;i>0;i--) snake[i]=snake[i-1];
    snake[0].x=hx; snake[0].y=hy;

    /* checa fruta */
    int fi=fruit_at(hx,hy);
    if(fi>=0){
        /* nao apaga cauda (cresce) */
        snakeLen++;
        int pts=fruits[fi].pts;
        if(powerActive==POWER_DOUBLE||powerActive==POWER_MEGA) pts*=2;
        pts*=combo;
        score+=pts;
        fruitsEaten++;
        combo++;
        if(combo>8)combo=8;
        comboTimer=25;

        char ptsbuf[16]; snprintf(ptsbuf,sizeof(ptsbuf),"+%d",pts);
        add_float(hx,hy,ptsbuf,fruits[fi].color);
        add_particles(hx,hy,fruits[fi].color,14);

        if(fruits[fi].power!=POWER_NONE) activate_power(fruits[fi].power,hx,hy);

        erase_fruit(fi);
        fruits[fi].alive=0;
        spawn_fruit(fi);

        /* nivel */
        int newlevel=(score/LEVEL_STEP)+1;
        if(newlevel>level){
            level=newlevel;
            biomeIdx=((level-1)/2)%5;
            speedMs=INITIAL_SPEED-(level-1)*10;
            if(speedMs<MIN_SPEED)speedMs=MIN_SPEED;
            /* redesenha arena com novo bioma */
            draw_arena_border();
            draw_arena_bg();
            draw_top_hud();
            draw_panel_frame();
            for(int k=0;k<FRUIT_COUNT;k++) draw_fruit(k);
            lastLevel=-1;
        }

        if(score>bestScore) bestScore=score;
    } else {
        /* apaga celula da cauda antiga */
        erase_cell(oldtail_x,oldtail_y);
    }

    /* redesenha cobra */
    draw_head(snake[0].x,snake[0].y);
    if(snakeLen>1){
        if(snakeLen==2) draw_tail(snake[1].x,snake[1].y);
        else {
            draw_body_seg(snake[1].x,snake[1].y,1);
            draw_tail(snake[snakeLen-1].x,snake[snakeLen-1].y);
        }
    }

    /* redesenha frutas (piscando) */
    for(int i=0;i<FRUIT_COUNT;i++) draw_fruit(i);

    update_particles();
    update_panel();
}

/* ========================= MAIN LOOP ========================= */
int main(void){
    /* configura console */
    hConsole=GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    /* tamanho da janela */
    {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(hConsole,&csbi);
        COORD size={(SHORT)CON_COLS,(SHORT)CON_ROWS+5};
        SetConsoleScreenBufferSize(hConsole,size);
        SMALL_RECT rect={0,0,(SHORT)(CON_COLS-1),(SHORT)(CON_ROWS+4)};
        SetConsoleWindowInfo(hConsole,TRUE,&rect);
    }

    /* titulo da janela */
    SetConsoleTitleA("Snake Turbo");
    hide_cursor();
    srand((unsigned)time(NULL));

    gameState=STATE_MENU;
    menuIndex=0;

    while(gameState!=STATE_EXIT){
        switch(gameState){

        /* ---- MENU ---- */
        case STATE_MENU:
            draw_menu();
            while(1){
                if(_kbhit()){
                    int k=_getch();
                    if(k==0||k==0xE0){k=_getch();
                        if(k==72&&menuIndex>0)menuIndex--;
                        else if(k==80&&menuIndex<2)menuIndex++;
                    }
                    else if((k=='w'||k=='W')&&menuIndex>0)menuIndex--;
                    else if((k=='s'||k=='S')&&menuIndex<2)menuIndex++;
                    else if(k=='\r'||k=='\n'){
                        if(menuIndex==0){gameState=STATE_PLAYING;break;}
                        if(menuIndex==1){gameState=STATE_RANKING;break;}
                        if(menuIndex==2){gameState=STATE_EXIT;break;}
                    }
                    else if(k==27){gameState=STATE_EXIT;break;}
                    draw_menu();
                }
                Sleep(30);
            }
            break;

        /* ---- PLAYING ---- */
        case STATE_PLAYING:
            init_game();
            while(gameRunning){
                /* input */
                while(_kbhit()){
                    int k=_getch();
                    if(k==0||k==0xE0){
                        k=_getch();
                        if((k==72)&&dir_y!=1){next_dx=0;next_dy=-1;}
                        else if((k==80)&&dir_y!=-1){next_dx=0;next_dy=1;}
                        else if((k==75)&&dir_x!=1){next_dx=-1;next_dy=0;}
                        else if((k==77)&&dir_x!=-1){next_dx=1;next_dy=0;}
                    }
                    else if((k=='w'||k=='W')&&dir_y!=1){next_dx=0;next_dy=-1;}
                    else if((k=='s'||k=='S')&&dir_y!=-1){next_dx=0;next_dy=1;}
                    else if((k=='a'||k=='A')&&dir_x!=1){next_dx=-1;next_dy=0;}
                    else if((k=='d'||k=='D')&&dir_x!=-1){next_dx=1;next_dy=0;}
                    else if(k=='p'||k=='P'){paused=!paused;update_panel();}
                    else if(k=='r'||k=='R'){gameState=STATE_RANKING;gameRunning=0;}
                    else if(k==27){gameState=STATE_EXIT;gameRunning=0;}
                }
                if(!paused) update_game();
                Sleep(speedMs);
            }
            if(gameState==STATE_PLAYING) gameState=STATE_GAMEOVER;
            break;

        /* ---- GAME OVER ---- */
        case STATE_GAMEOVER:
            show_gameover();
            {
                char pname[32]="";
                input_name(pname,sizeof(pname));
                insert_ranking(pname,score);
            }
            /* aguarda input */
            while(1){
                if(_kbhit()){
                    int k=_getch();
                    if(k=='\r'||k=='\n'){gameState=STATE_PLAYING;break;}
                    if(k=='r'||k=='R'){gameState=STATE_RANKING;break;}
                    if(k==27){gameState=STATE_EXIT;break;}
                }
                Sleep(50);
            }
            break;

        /* ---- RANKING ---- */
        case STATE_RANKING:
            draw_ranking_screen();
            while(!_kbhit()) Sleep(50);
            _getch();
            gameState=STATE_MENU;
            menuIndex=0;
            break;

        default:
            gameState=STATE_EXIT;
        }
    }

    clrscr();
    show_cursor();
    set_color(C_RESET);
    printf("Obrigado por jogar Snake Turbo!\n");
    return 0;
}