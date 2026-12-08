/*
 * TOVUQ OVI 3D / BIRD HUNT 3D - haqiqiy 3D birinchi shaxs (CS2 uslubida) ov o'yini
 * Til: C (raylib kutubxonasi bilan). Tillar: O'zbekcha, English, Русский, Türkçe
 *
 * KERAKLI: raylib 5.x (5.5 bilan sinalgan) - https://www.raylib.com Boshqa fayl kerak emas:
 * barcha modellar kod bilan yasaladi, tovushlar ham kod bilan sintez qilinadi.
 *
 * Kompilyatsiya:
 *   Windows (w64devkit / raylib installer):
 *       gcc tovuq_ovi_3d.c -o tovuq_ovi_3d.exe -lraylib -lopengl32 -lgdi32 -lwinmm
 *   Linux:
 *       gcc tovuq_ovi_3d.c -o tovuq_ovi_3d -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
 *   macOS:
 *       clang tovuq_ovi_3d.c -o tovuq_ovi_3d -lraylib -framework OpenGL -framework Cocoa -framework IOKit
 *
 * Rus va turk tillari uchun kompyuterda Unicode shrift (Arial, DejaVu Sans, ...) kerak;
 * dastur uni o'zi qidiradi. Topilmasa faqat O'zbekcha va English tanlanadi.
 * Xohlasangiz o'yin papkasiga "font.ttf" nomli shrift tashlashingiz mumkin.
 *
 * BOSHQARUV:
 *   Sichqoncha = qarash | Chap tugma = otish | O'ng tugma = nishonga olish (zoom)
 *   WASD = yurish | Shift = yugurish | 1 2 3 yoki g'ildirak = qurol | R = o'q to'ldirish
 *   G = dinamit | ESC = pauza
 */
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#include <time.h>

#define SCR_W 1280
#define SCR_H 720
#define GAME_SECONDS 60
#define LANG_COUNT 4
#define SAVE_FILE "tovuq3d_best.dat"
#define MAX_HP 100
#define NBUSH 40
#define NTREE 150
#define NDECOR 320
#define NMISSIONS 3
#define MISSION_BONUS_PTS 100
#define MISSION_BONUS_SEC 5
#define MISSION_BONUS_HP 25
#define NPART 600
#define NTRACER 24
#define NFLY 3
#define PI_F 3.14159265f

enum {
    S_TITLE, S_SUB, S_DIFF, S_EASY, S_NORMAL, S_HARD,
    S_STORY, S_TARGETS, S_A0, S_A1, S_A2, S_A3, S_A4, S_A5, S_A6, S_A7, S_DONT, S_THREAT,
    S_CTRLH, S_CTRL0, S_CTRL1, S_CTRL2, S_CTRL3, S_CTRL4, S_CTRL5, S_WI0, S_WI1, S_WI2,
    S_SCORE, S_BESTL, S_TIME, S_COMBO,
    S_RELOADING, S_NOAMMO, S_GOLD, S_FOX, S_BOOM, S_NODYN, S_HEADSHOT, S_BOAR, S_BOARDOWN, S_DAMAGE,
    S_PAUSED, S_RESUME, S_ENDRUN,
    S_TIMEUP, S_QUIT, S_DIED, S_FINAL, S_HITS, S_ACC, S_MSUM, S_BEST, S_NEWREC,
    S_RANK0, S_RANK1, S_RANK2, S_RANK3, S_AGAIN,
    S_W0, S_W1, S_W2, S_DYN, S_MHEAD, S_BRIEF, S_PRESS, S_MDONE,
    S_M0, S_M1, S_M2, S_M3, S_M4, S_M5, S_M6, S_M7, S_M8, S_M9, S_M10,
    S_FONTMISSING,
    S_COUNT
};

static const char *lang_names[LANG_COUNT] = { "O'zbekcha", "English", "Русский", "Türkçe" };

static const char *T[LANG_COUNT][S_COUNT] = {
    { /* ---- O'zbekcha ---- */
        "TOVUQ OVI 3D", "O'rmondagi birinchi shaxs ovi",
        "Qiyinlik darajasini tanlang", "Oson", "O'rta", "Qiyin",
        "Siz o'rmon chetida turibsiz. Butalar orasidan tovuqlar, kurkalar va tuyaqushlar chiqadi, osmonda o'rdaklar uchadi. %d soniya ichida iloji boricha ko'proq ovlang va vazifalarni bajaring!",
        "Nishonlar", "Tovuq", "Jo'ja", "Kurka", "Tuyaqush", "OLTIN tovuq", "Tulki", "O'rdak", "To'ng'iz", "otmang!",
        "DIQQAT: yovvoyi to'ng'iz sizga qarab yuguradi! Uni to'xtating, aks holda jonidan ayrilasiz. Boshga otsangiz zarar va ochko 2 baravar!",
        "Boshqaruv",
        "Sichqoncha - atrofga qarash",
        "Chap tugma - otish   |   O'ng tugma - nishonga olish (zoom)",
        "W A S D - yurish   |   Shift - yugurish",
        "1 2 3 yoki g'ildirak - qurol   |   R - o'q to'ldirish",
        "G - dinamit otish",
        "ESC - pauza",
        "Pistolet: aniq, 8 o'q", "Miltiq: sochma o'q, bir o'qda bir nechta nishon", "Avtomat: juda tez, 20 o'q, qattiq tepadi",
        "Ochko", "Rekord", "Vaqt", "Seriya x%d",
        "O'q to'ldirilmoqda...", "Zaxira o'q qolmadi!", "OLTIN TOVUQ! +%d", "Tulkini urdingiz! %d", "PORTLASH! +%d",
        "Dinamit tugadi!", "BOSHGA! +%d", "DIQQAT! YOVVOYI TO'NG'IZ KELYAPTI!", "To'ng'iz yengildi! +%d", "To'ng'iz sizni urdi! -%d HP",
        "PAUZA", "Davom etish: ESC yoki bosing", "O'yinni tugatish: Q",
        "Vaqt tugadi!", "O'yin tugatildi.", "Siz halok bo'ldingiz!",
        "Yakuniy ochko: %d", "Ovlangan qushlar: %d", "Aniqlik: %d%%", "Bajarilgan vazifalar: %d/3", "Rekord: %d", "YANGI REKORD!",
        "Daraja: Yangi ovchi", "Daraja: Ovchi", "Daraja: Merg'an", "Daraja: Afsonaviy ovchi",
        "Yana o'ynash: Enter yoki bosing   |   Chiqish: ESC",
        "Pistolet", "Miltiq", "Avtomat", "Dinamit", "Vazifalar",
        "Bu raund vazifalari (har biri: +%d ochko, +%d soniya, +25 HP)",
        "Boshlash uchun bosing yoki Enter bosing",
        "VAZIFA BAJARILDI! +%d ochko, +%d soniya",
        "Qush", "Oltin", "O'rdak", "Kurka", "Tuyaqush", "Seriya", "Bir o'qda 2", "Portlash x3", "Ochko", "To'ng'iz", "Boshga",
        "(shrift topilmadi)"
    },
    { /* ---- English ---- */
        "BIRD HUNT 3D", "First-person forest hunt",
        "Choose a difficulty", "Easy", "Normal", "Hard",
        "You stand at the edge of a forest. Chickens, turkeys and ostriches pop out of the bushes while ducks fly across the sky. Hunt as many as you can in %d seconds and complete the missions!",
        "Targets", "Chicken", "Chick", "Turkey", "Ostrich", "GOLDEN chicken", "Fox", "Duck", "Boar", "don't shoot!",
        "WARNING: a wild boar will charge straight at you! Stop it or you'll lose health. Headshots do double damage and double points!",
        "Controls",
        "Mouse - look around",
        "Left button - fire   |   Right button - aim down sights (zoom)",
        "W A S D - move   |   Shift - run",
        "1 2 3 or mouse wheel - weapon   |   R - reload",
        "G - throw dynamite",
        "ESC - pause",
        "Pistol: accurate, 8 rounds", "Shotgun: spread shot, several targets per blast", "SMG: very fast, 20 rounds, kicks hard",
        "Score", "Best", "Time", "Streak x%d",
        "Reloading...", "No reserve ammo!", "GOLDEN CHICKEN! +%d", "You hit the fox! %d", "BOOM! +%d",
        "Out of dynamite!", "HEADSHOT! +%d", "WARNING! A WILD BOAR IS CHARGING!", "Boar down! +%d", "The boar hit you! -%d HP",
        "PAUSED", "Resume: ESC or click", "End the run: Q",
        "Time's up!", "Run ended.", "You died!",
        "Final score: %d", "Birds hunted: %d", "Accuracy: %d%%", "Missions completed: %d/3", "Best: %d", "NEW RECORD!",
        "Rank: Rookie", "Rank: Hunter", "Rank: Sharpshooter", "Rank: Legendary Hunter",
        "Play again: Enter or click   |   Quit: ESC",
        "Pistol", "Shotgun", "SMG", "Dynamite", "Missions",
        "Missions this round (each one: +%d points, +%d sec, +25 HP)",
        "Click or press Enter to start",
        "MISSION COMPLETE! +%d points, +%d sec",
        "Birds", "Golden", "Ducks", "Turkeys", "Ostriches", "Streak", "Double shot", "Blast x3", "Score", "Boar", "Headshots",
        "(font not found)"
    },
    { /* ---- Русский ---- */
        "ОХОТА НА ПТИЦ 3D", "Охота в лесу от первого лица",
        "Выберите сложность", "Легко", "Средне", "Сложно",
        "Вы стоите на опушке леса. Из-за кустов выскакивают куры, индейки и страусы, а в небе летают утки. Подстрелите как можно больше за %d секунд и выполните задания!",
        "Цели", "Курица", "Цыплёнок", "Индейка", "Страус", "ЗОЛОТАЯ курица", "Лиса", "Утка", "Кабан", "не стрелять!",
        "ВНИМАНИЕ: дикий кабан бежит прямо на вас! Остановите его, иначе потеряете здоровье. Попадание в голову даёт двойной урон и двойные очки!",
        "Управление",
        "Мышь - осмотр",
        "Левая кнопка - огонь   |   Правая кнопка - прицеливание (зум)",
        "W A S D - движение   |   Shift - бег",
        "1 2 3 или колесо - оружие   |   R - перезарядка",
        "G - бросить динамит",
        "ESC - пауза",
        "Пистолет: точный, 8 патронов", "Дробовик: дробь, несколько целей за выстрел", "Автомат: очень быстрый, 20 патронов, сильная отдача",
        "Очки", "Рекорд", "Время", "Серия x%d",
        "Перезарядка...", "Запас патронов закончился!", "ЗОЛОТАЯ КУРИЦА! +%d", "Вы попали в лису! %d", "ВЗРЫВ! +%d",
        "Динамит закончился!", "В ГОЛОВУ! +%d", "ВНИМАНИЕ! НА ВАС НЕСЁТСЯ КАБАН!", "Кабан повержен! +%d", "Кабан ударил вас! -%d HP",
        "ПАУЗА", "Продолжить: ESC или клик", "Завершить: Q",
        "Время вышло!", "Забег окончен.", "Вы погибли!",
        "Итоговый счёт: %d", "Подстрелено птиц: %d", "Точность: %d%%", "Выполнено заданий: %d/3", "Рекорд: %d", "НОВЫЙ РЕКОРД!",
        "Ранг: Новичок", "Ранг: Охотник", "Ранг: Меткий стрелок", "Ранг: Легендарный охотник",
        "Ещё раз: Enter или клик   |   Выход: ESC",
        "Пистолет", "Дробовик", "Автомат", "Динамит", "Задачи",
        "Задания раунда (за каждое: +%d очков, +%d сек, +25 HP)",
        "Нажмите или Enter, чтобы начать",
        "ЗАДАНИЕ ВЫПОЛНЕНО! +%d очков, +%d сек",
        "Птицы", "Золотая", "Утки", "Индейки", "Страусы", "Серия", "Дуплет", "Взрыв x3", "Очки", "Кабан", "В голову",
        "(шрифт не найден)"
    },
    { /* ---- Türkçe ---- */
        "KUŞ AVI 3D", "Ormanda birinci şahıs av",
        "Zorluk seviyesini seç", "Kolay", "Orta", "Zor",
        "Ormanın kenarında duruyorsun. Çalıların arkasından tavuklar, hindiler ve devekuşları fırlıyor, gökyüzünde ördekler uçuyor. %d saniyede olabildiğince çok avla ve görevleri tamamla!",
        "Hedefler", "Tavuk", "Civciv", "Hindi", "Devekuşu", "ALTIN tavuk", "Tilki", "Ördek", "Yaban domuzu", "vurma!",
        "DİKKAT: yaban domuzu üzerine saldıracak! Onu durdur, yoksa canını kaybedersin. Kafa atışı çift hasar ve çift puan verir!",
        "Kontroller",
        "Fare - etrafa bak",
        "Sol tuş - ateş   |   Sağ tuş - nişan al (yakınlaştırma)",
        "W A S D - hareket   |   Shift - koş",
        "1 2 3 veya tekerlek - silah   |   R - şarjör",
        "G - dinamit at",
        "ESC - duraklat",
        "Tabanca: isabetli, 8 mermi", "Pompalı: saçma, tek atışta birden çok hedef", "Otomatik: çok hızlı, 20 mermi, sert tepiyor",
        "Puan", "Rekor", "Süre", "Seri x%d",
        "Şarjör dolduruluyor...", "Yedek mermi kalmadı!", "ALTIN TAVUK! +%d", "Tilkiyi vurdun! %d", "PATLAMA! +%d",
        "Dinamit bitti!", "KAFA ATIŞI! +%d", "DİKKAT! YABAN DOMUZU SALDIRIYOR!", "Yaban domuzu öldü! +%d", "Yaban domuzu sana çarptı! -%d HP",
        "DURAKLATILDI", "Devam: ESC veya tıkla", "Bitir: Q",
        "Süre doldu!", "Oyun bitti.", "Öldün!",
        "Toplam puan: %d", "Vurulan kuş: %d", "İsabet oranı: %%%d", "Tamamlanan görev: %d/3", "Rekor: %d", "YENİ REKOR!",
        "Rütbe: Çaylak", "Rütbe: Avcı", "Rütbe: Keskin Nişancı", "Rütbe: Efsane Avcı",
        "Tekrar: Enter veya tıkla   |   Çıkış: ESC",
        "Tabanca", "Pompalı", "Otomatik", "Dinamit", "Görevler",
        "Bu turun görevleri (her biri: +%d puan, +%d sn, +25 HP)",
        "Başlamak için tıkla veya Enter'a bas",
        "GÖREV TAMAM! +%d puan, +%d sn",
        "Kuş", "Altın", "Ördek", "Hindi", "Devekuşu", "Seri", "Çifte atış", "Patlama x3", "Puan", "Domuz", "Kafa atışı",
        "(yazı tipi bulunamadı)"
    }
};

static int cur = 0;
#define TXT(id) (T[cur][id])

/* ------------------------------------------------------------------ */
/* Yordamchi funksiyalar                                               */
/* ------------------------------------------------------------------ */
static float frand(void) { return (float)GetRandomValue(0, 10000) / 10000.0f; }
static float frange(float a, float b) { return a + (b - a) * frand(); }
static float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
static Color rgb(int r, int g, int b) { Color c = { (unsigned char)r, (unsigned char)g, (unsigned char)b, 255 }; return c; }
static Color rgba(int r, int g, int b, int a) { Color c = { (unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a }; return c; }
static Color mixc(Color a, Color b, float t) {
    return rgba((int)(a.r + (b.r - a.r) * t), (int)(a.g + (b.g - a.g) * t),
                (int)(a.b + (b.b - a.b) * t), (int)(a.a + (b.a - a.a) * t));
}

static const char *fmt(const char *f, ...) {
    static char buf[8][1024];
    static int n = 0;
    va_list ap;
    char *b = buf[n++ & 7];
    va_start(ap, f);
    vsnprintf(b, 1024, f, ap);
    va_end(ap);
    return b;
}

static Vector3 v3(float x, float y, float z) { Vector3 v = { x, y, z }; return v; }
static Vector3 fwd_vec(float yaw, float pitch) {
    return v3(sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch));
}
static Vector3 right_of(Vector3 f) { return Vector3Normalize(Vector3CrossProduct(f, v3(0, 1, 0))); }

/* Yo'nalish bo'yicha matritsa (z = dir) */
static Matrix basis_dir(Vector3 pos, Vector3 dir) {
    Vector3 z = Vector3Normalize(dir), up = fabsf(z.y) > 0.98f ? v3(1, 0, 0) : v3(0, 1, 0);
    Vector3 x = Vector3Normalize(Vector3CrossProduct(up, z)), y = Vector3CrossProduct(z, x);
    Matrix m = MatrixIdentity();
    m.m0 = x.x; m.m1 = x.y; m.m2 = x.z;
    m.m4 = y.x; m.m5 = y.y; m.m6 = y.z;
    m.m8 = z.x; m.m9 = z.y; m.m10 = z.z;
    m.m12 = pos.x; m.m13 = pos.y; m.m14 = pos.z;
    return m;
}

/* ------------------------------------------------------------------ */
/* Shrift va matn                                                      */
/* ------------------------------------------------------------------ */
static Font gfont;
static int font_ok = 0;

static void load_font(void) {
    static const char *paths[] = {
        "font.ttf",
        "C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf", "C:/Windows/Fonts/tahoma.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf", "/Library/Fonts/Arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/usr/share/fonts/dejavu/DejaVuSans.ttf", "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/liberation/LiberationSans-Regular.ttf", "/usr/share/fonts/noto/NotoSans-Regular.ttf",
        "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf", NULL
    };
    int cps[700], n = 0, c, i;
    static const int extra[] = { 0x11E, 0x11F, 0x130, 0x131, 0x15E, 0x15F, 0x401, 0x451, 0x2013, 0x2014, 0x2022, 0x25B6 };
    for (c = 32; c < 127; c++) cps[n++] = c;
    for (c = 160; c < 256; c++) cps[n++] = c;
    for (c = 0x410; c <= 0x44F; c++) cps[n++] = c;
    for (i = 0; i < (int)(sizeof extra / sizeof extra[0]); i++) cps[n++] = extra[i];
    for (i = 0; paths[i]; i++)
        if (FileExists(paths[i])) {
            Font f = LoadFontEx(paths[i], 44, cps, n);
            if (f.texture.id > 0 && f.glyphCount > 0) {
                gfont = f;
                SetTextureFilter(gfont.texture, TEXTURE_FILTER_BILINEAR);
                font_ok = 1;
                return;
            }
        }
    gfont = GetFontDefault();
}

static float txt_w(const char *s, float size) { return MeasureTextEx(gfont, s, size, size / 14.0f).x; }
static void txt(const char *s, float x, float y, float size, Color c) {
    float sp = size / 14.0f;
    DrawTextEx(gfont, s, (Vector2){ x + 1.5f, y + 1.5f }, size, sp, rgba(0, 0, 0, c.a / 2));
    DrawTextEx(gfont, s, (Vector2){ x, y }, size, sp, c);
}
static void txt_c(const char *s, float cx, float y, float size, Color c) { txt(s, cx - txt_w(s, size) / 2, y, size, c); }
static void txt_r(const char *s, float rx, float y, float size, Color c) { txt(s, rx - txt_w(s, size), y, size, c); }

/* Matnni so'zlar bo'yicha qatorlarga bo'lib chizadi, ishlatilgan balandlikni qaytaradi */
static float txt_wrap(const char *s, float x, float y, float maxw, float size, Color c) {
    char line[1300], word[128];
    int li = 0, wi = 0;
    float yy = y;
    const char *p = s;
    line[0] = 0;
    for (;; p++) {
        if (*p == ' ' || *p == 0) {
            word[wi] = 0;
            if (wi > 0) {
                char test[1300];
                snprintf(test, sizeof test, "%s%s%s", line, li ? " " : "", word);
                if (li && txt_w(test, size) > maxw) {
                    txt(line, x, yy, size, c);
                    yy += size * 1.25f;
                    snprintf(line, sizeof line, "%s", word);
                    li = (int)strlen(line);
                } else {
                    snprintf(line, sizeof line, "%s", test);
                    li = (int)strlen(line);
                }
            }
            wi = 0;
            if (*p == 0) break;
        } else if (wi < 126) word[wi++] = *p;
    }
    if (li) { txt(line, x, yy, size, c); yy += size * 1.25f; }
    return yy - y;
}

/* ------------------------------------------------------------------ */
/* Tovush: hammasi kod bilan sintez qilinadi                           */
/* ------------------------------------------------------------------ */
#define SR 22050
enum { SN_PISTOL, SN_SHOTGUN, SN_SMG, SN_RELOAD, SN_HIT, SN_HEAD, SN_CLICK, SN_BOOM, SN_SQUAWK,
       SN_QUACK, SN_BOAR, SN_HURT, SN_CHIME, SN_YELP, SN_CHIRP, SN_WHOOSH, SN_COUNT };
#define POOL 4
static Sound snd[SN_COUNT][POOL];
static int snd_next[SN_COUNT];
static int audio_ok = 0;

static unsigned rng_state = 12345u;
static float noise(void) {
    rng_state ^= rng_state << 13; rng_state ^= rng_state >> 17; rng_state ^= rng_state << 5;
    return (float)(rng_state & 0xFFFF) / 32768.0f - 1.0f;
}

static float synth_sample(int id, float t, float dur) {
    static float lp = 0, lp2 = 0;
    float n = noise(), v = 0;
    const float tp = 6.2831853f;
    if (t == 0) { lp = 0; lp2 = 0; }
    switch (id) {
        case SN_PISTOL:  lp += (n - lp) * 0.5f;  v = (lp * 0.9f * expf(-t * 38.0f) + sinf(tp * 120.0f * t) * 0.7f * expf(-t * 28.0f)); break;
        case SN_SHOTGUN: lp += (n - lp) * 0.35f; v = (lp * 1.1f * expf(-t * 11.0f) + sinf(tp * 65.0f * t) * 0.9f * expf(-t * 9.0f)); break;
        case SN_SMG:     lp += (n - lp) * 0.6f;  v = (lp * 0.9f * expf(-t * 60.0f) + sinf(tp * 190.0f * t) * 0.5f * expf(-t * 45.0f)); break;
        case SN_RELOAD: {
            static const float ts[3] = { 0.04f, 0.38f, 0.56f };
            int i;
            for (i = 0; i < 3; i++)
                if (t > ts[i]) v += n * 0.55f * expf(-(t - ts[i]) * 85.0f) + sinf(tp * (400.0f + 160.0f * i) * t) * 0.3f * expf(-(t - ts[i]) * 70.0f);
            break;
        }
        case SN_HIT:   v = sinf(tp * 880.0f * t) * expf(-t * 32.0f) * 0.8f + n * 0.2f * expf(-t * 60.0f); break;
        case SN_HEAD:  v = (sinf(tp * 1320.0f * t) + 0.6f * sinf(tp * 1980.0f * t)) * expf(-t * 14.0f) * 0.6f; break;
        case SN_CLICK: v = n * 0.7f * expf(-t * 140.0f) + sinf(tp * 900.0f * t) * 0.3f * expf(-t * 120.0f); break;
        case SN_BOOM:  lp += (n - lp) * 0.07f; lp2 += (lp - lp2) * 0.2f; v = lp2 * 6.0f * expf(-t * 2.6f) + sinf(tp * 48.0f * t) * 0.8f * expf(-t * 3.2f); break;
        case SN_SQUAWK: { float f = 750.0f - 450.0f * t / dur + 60.0f * sinf(tp * 28.0f * t);
                          float ph = f * t; v = (2.0f * (ph - floorf(ph + 0.5f))) * 0.55f * expf(-t * 7.0f) + n * 0.06f; break; }
        case SN_QUACK: { float tt = t < 0.16f ? t : (t < 0.3f ? t - 0.16f : -1.0f);
                         if (tt >= 0) { float ph = (520.0f - 150.0f * tt) * tt; v = (ph - floorf(ph) < 0.4f ? 0.5f : -0.5f) * expf(-tt * 10.0f); } break; }
        case SN_BOAR:  { float am = 0.55f + 0.45f * sinf(tp * 24.0f * t); float ph = 70.0f * t; lp += (n - lp) * 0.3f;
                         v = ((ph - floorf(ph)) * 2.0f - 1.0f) * am * 0.7f * expf(-t * 2.4f) + lp * 0.35f * expf(-t * 3.0f); break; }
        case SN_HURT:  lp += (n - lp) * 0.2f; v = lp * 1.2f * expf(-t * 14.0f) + sinf(tp * 70.0f * t) * 0.9f * expf(-t * 12.0f); break;
        case SN_CHIME: { static const float fr[3] = { 523.25f, 659.25f, 783.99f }; int i;
                         for (i = 0; i < 3; i++) { if (t > i * 0.11f) v += sinf(tp * fr[i] * (t - i * 0.11f)) * expf(-(t - i * 0.11f) * 6.0f) * 0.35f; }
                         break; }
        case SN_YELP:  { float f = 900.0f + 700.0f * t / dur; v = sinf(tp * f * t) * expf(-t * 8.0f) * 0.6f; break; }
        case SN_CHIRP: { float f = 2400.0f + 1100.0f * sinf(tp * 9.0f * t) + 600.0f * t / dur; v = sinf(tp * f * t) * expf(-t * 9.0f) * 0.35f; break; }
        case SN_WHOOSH: lp += (n - lp) * 0.12f; v = lp * 1.4f * sinf(3.14159f * t / dur); break;
        default: break;
    }
    return v;
}

static void make_sound(int id, float dur, float gain) {
    int i, p, n = (int)(dur * SR);
    short *d = (short *)MemAlloc((unsigned)n * sizeof(short));
    Wave w;
    rng_state = 12345u + (unsigned)id * 7919u;
    for (i = 0; i < n; i++) {
        float t = (float)i / SR, v = synth_sample(id, t, dur) * gain;
        float fade = (n - i) < 200 ? (float)(n - i) / 200.0f : 1.0f;
        v = clampf(v * fade, -1.0f, 1.0f);
        d[i] = (short)(v * 30000.0f);
    }
    w.frameCount = (unsigned)n; w.sampleRate = SR; w.sampleSize = 16; w.channels = 1; w.data = d;
    snd[id][0] = LoadSoundFromWave(w);
    for (p = 1; p < POOL; p++) snd[id][p] = LoadSoundAlias(snd[id][0]);
    MemFree(d);
}

static void init_audio(void) {
    InitAudioDevice();
    audio_ok = IsAudioDeviceReady();
    if (!audio_ok) return;
    SetMasterVolume(0.8f);
    make_sound(SN_PISTOL, 0.30f, 0.9f);  make_sound(SN_SHOTGUN, 0.55f, 0.95f); make_sound(SN_SMG, 0.18f, 0.8f);
    make_sound(SN_RELOAD, 0.75f, 0.8f);  make_sound(SN_HIT, 0.12f, 0.8f);      make_sound(SN_HEAD, 0.30f, 0.8f);
    make_sound(SN_CLICK, 0.08f, 0.8f);   make_sound(SN_BOOM, 1.40f, 0.95f);    make_sound(SN_SQUAWK, 0.32f, 0.8f);
    make_sound(SN_QUACK, 0.34f, 0.8f);   make_sound(SN_BOAR, 0.80f, 0.9f);     make_sound(SN_HURT, 0.35f, 0.95f);
    make_sound(SN_CHIME, 0.75f, 0.8f);   make_sound(SN_YELP, 0.22f, 0.8f);     make_sound(SN_CHIRP, 0.22f, 0.7f);
    make_sound(SN_WHOOSH, 0.25f, 0.5f);
}

static void play(int id, float vol, float pitch, float pan) {
    Sound *s;
    if (!audio_ok) return;
    s = &snd[id][snd_next[id]++ % POOL];
    SetSoundVolume(*s, vol);
    SetSoundPitch(*s, pitch);
    SetSoundPan(*s, pan);
    PlaySound(*s);
}

/* ------------------------------------------------------------------ */
/* Shaderlar: yorug'lik + tuman, osmon                                 */
/* ------------------------------------------------------------------ */
static const char *VS_LIT =
    "#version 330\n"
    "in vec3 vertexPosition; in vec2 vertexTexCoord; in vec3 vertexNormal; in vec4 vertexColor;\n"
    "uniform mat4 mvp; uniform mat4 matModel; uniform mat4 matNormal;\n"
    "out vec3 fragPos; out vec3 fragNormal; out vec4 fragColor;\n"
    "void main(){\n"
    "  fragPos = vec3(matModel*vec4(vertexPosition,1.0));\n"
    "  fragNormal = normalize(vec3(matNormal*vec4(vertexNormal,0.0)));\n"
    "  fragColor = vertexColor;\n"
    "  gl_Position = mvp*vec4(vertexPosition,1.0);\n"
    "}\n";

static const char *FS_LIT =
    "#version 330\n"
    "in vec3 fragPos; in vec3 fragNormal; in vec4 fragColor;\n"
    "uniform vec4 colDiffuse; uniform vec3 viewPos; uniform vec3 lightDir; uniform vec3 fogColor;\n"
    "uniform float fogDensity; uniform float uGround; uniform float uEmissive;\n"
    "out vec4 finalColor;\n"
    "float hash(vec2 p){ return fract(sin(dot(p, vec2(127.1,311.7)))*43758.5453); }\n"
    "float vnoise(vec2 p){ vec2 i=floor(p), f=fract(p); f=f*f*(3.0-2.0*f);\n"
    "  return mix(mix(hash(i),hash(i+vec2(1.0,0.0)),f.x), mix(hash(i+vec2(0.0,1.0)),hash(i+vec2(1.0,1.0)),f.x), f.y); }\n"
    "void main(){\n"
    "  vec3 n = normalize(fragNormal);\n"
    "  vec4 base = colDiffuse*fragColor;\n"
    "  if (uGround > 0.5) {\n"
    "    float g = 0.70 + 0.34*vnoise(fragPos.xz*0.30) + 0.20*vnoise(fragPos.xz*2.6) + 0.10*vnoise(fragPos.xz*9.0);\n"
    "    base.rgb *= g;\n"
    "  }\n"
    "  vec3 L = normalize(-lightDir);\n"
    "  float diff = max(dot(n, L), 0.0);\n"
    "  vec3 V = normalize(viewPos - fragPos);\n"
    "  vec3 Hh = normalize(V + L);\n"
    "  float spec = pow(max(dot(n, Hh), 0.0), 36.0) * 0.20;\n"
    "  vec3 hemi = mix(vec3(0.26,0.25,0.21), vec3(0.42,0.52,0.68), n.y*0.5+0.5);\n"
    "  vec3 col = base.rgb*(hemi + diff*vec3(1.0,0.94,0.82)*0.88) + spec*vec3(1.0,0.97,0.9);\n"
    "  col = mix(col, base.rgb, uEmissive);\n"
    "  float d = length(viewPos - fragPos);\n"
    "  float f = 1.0 - exp(-pow(d*fogDensity, 1.35));\n"
    "  col = mix(col, fogColor, clamp(f, 0.0, 1.0));\n"
    "  finalColor = vec4(col, base.a);\n"
    "}\n";

static const char *FS_SKY =
    "#version 330\n"
    "in vec3 fragPos; in vec3 fragNormal; in vec4 fragColor;\n"
    "uniform vec3 viewPos; uniform vec3 sunDir;\n"
    "out vec4 finalColor;\n"
    "void main(){\n"
    "  vec3 d = normalize(fragPos - viewPos);\n"
    "  float h = clamp(d.y, 0.0, 1.0);\n"
    "  vec3 horizon = vec3(0.78,0.86,0.93);\n"
    "  vec3 zenith = vec3(0.20,0.43,0.82);\n"
    "  vec3 c = mix(horizon, zenith, pow(h, 0.5));\n"
    "  if (d.y < 0.0) c = horizon*0.96;\n"
    "  float s = max(dot(d, normalize(sunDir)), 0.0);\n"
    "  c += vec3(1.0,0.92,0.65)*(pow(s,700.0)*3.0 + pow(s,14.0)*0.22);\n"
    "  finalColor = vec4(c, 1.0);\n"
    "}\n";

static Shader lit, skysh;
static int loc_view, loc_light, loc_fogc, loc_fogd, loc_ground, loc_em, loc_sky_view, loc_sky_sun;
static const Vector3 SUN_DIR = { 0.50f, 0.62f, 0.34f };
static const Vector3 FOG_COL = { 0.78f, 0.86f, 0.93f };

enum { PR_SPHERE, PR_CUBE, PR_CYL, PR_CONE, PR_PLANE, PR_COUNT };
static Mesh pm[PR_COUNT];
static Material pmat, skymat;
static float cur_em = -1, cur_ground = -1;

static void init_gfx(void) {
    Vector3 sun = Vector3Normalize(SUN_DIR), ld = Vector3Negate(sun);
    float fd = 0.0072f;
    lit = LoadShaderFromMemory(VS_LIT, FS_LIT);
    skysh = LoadShaderFromMemory(VS_LIT, FS_SKY);
    loc_view = GetShaderLocation(lit, "viewPos");
    loc_light = GetShaderLocation(lit, "lightDir");
    loc_fogc = GetShaderLocation(lit, "fogColor");
    loc_fogd = GetShaderLocation(lit, "fogDensity");
    loc_ground = GetShaderLocation(lit, "uGround");
    loc_em = GetShaderLocation(lit, "uEmissive");
    loc_sky_view = GetShaderLocation(skysh, "viewPos");
    loc_sky_sun = GetShaderLocation(skysh, "sunDir");
    SetShaderValue(lit, loc_light, &ld, SHADER_UNIFORM_VEC3);
    SetShaderValue(lit, loc_fogc, &FOG_COL, SHADER_UNIFORM_VEC3);
    SetShaderValue(lit, loc_fogd, &fd, SHADER_UNIFORM_FLOAT);
    SetShaderValue(skysh, loc_sky_sun, &sun, SHADER_UNIFORM_VEC3);
    pm[PR_SPHERE] = GenMeshSphere(1.0f, 14, 18);
    pm[PR_CUBE]   = GenMeshCube(1.0f, 1.0f, 1.0f);
    pm[PR_CYL]    = GenMeshCylinder(1.0f, 1.0f, 14);
    pm[PR_CONE]   = GenMeshCone(1.0f, 1.0f, 14);
    pm[PR_PLANE]  = GenMeshPlane(1.0f, 1.0f, 1, 1);
    pmat = LoadMaterialDefault();
    pmat.shader = lit;
    skymat = LoadMaterialDefault();
    skymat.shader = skysh;
}

static void set_fog(float density) { SetShaderValue(lit, loc_fogd, &density, SHADER_UNIFORM_FLOAT); }

static void prim(int t, Matrix parent, float x, float y, float z, float rx, float ry, float rz,
                 float sx, float sy, float sz, Color c, float em, float ground) {
    Matrix l = MatrixMultiply(MatrixMultiply(MatrixScale(sx, sy, sz), MatrixRotateXYZ(v3(rx, ry, rz))),
                              MatrixTranslate(x, y, z));
    Matrix m = MatrixMultiply(l, parent);
    if (em != cur_em) { SetShaderValue(lit, loc_em, &em, SHADER_UNIFORM_FLOAT); cur_em = em; }
    if (ground != cur_ground) { SetShaderValue(lit, loc_ground, &ground, SHADER_UNIFORM_FLOAT); cur_ground = ground; }
    pmat.maps[MATERIAL_MAP_DIFFUSE].color = c;
    DrawMesh(pm[t], pmat, m);
}

static void sph(Matrix p, float x, float y, float z, float sx, float sy, float sz, Color c) {
    prim(PR_SPHERE, p, x, y, z, 0, 0, 0, sx, sy, sz, c, 0, 0);
}
static void sphr(Matrix p, float x, float y, float z, float rx, float ry, float rz, float sx, float sy, float sz, Color c) {
    prim(PR_SPHERE, p, x, y, z, rx, ry, rz, sx, sy, sz, c, 0, 0);
}
static void sphe(Matrix p, float x, float y, float z, float sx, float sy, float sz, Color c, float em) {
    prim(PR_SPHERE, p, x, y, z, 0, 0, 0, sx, sy, sz, c, em, 0);
}
static void cube(Matrix p, float x, float y, float z, float rx, float ry, float rz, float sx, float sy, float sz, Color c) {
    prim(PR_CUBE, p, x, y, z, rx, ry, rz, sx, sy, sz, c, 0, 0);
}
static void cubee(Matrix p, float x, float y, float z, float rx, float ry, float rz, float sx, float sy, float sz, Color c, float em) {
    prim(PR_CUBE, p, x, y, z, rx, ry, rz, sx, sy, sz, c, em, 0);
}
/* silindr: pastki markazi (x,y,z), yo'nalishi +Y (rx,ry,rz bilan aylantiriladi), radius r, uzunlik len */
static void cyl(Matrix p, float x, float y, float z, float rx, float ry, float rz, float r, float len, Color c) {
    prim(PR_CYL, p, x, y, z, rx, ry, rz, r, len, r, c, 0, 0);
}
static void cone(Matrix p, float x, float y, float z, float rx, float ry, float rz, float r, float len, Color c) {
    prim(PR_CONE, p, x, y, z, rx, ry, rz, r, len, r, c, 0, 0);
}

static Matrix M_at(Vector3 pos, float yaw, float scale) {
    return MatrixMultiply(MatrixMultiply(MatrixScale(scale, scale, scale), MatrixRotateY(yaw)),
                          MatrixTranslate(pos.x, pos.y, pos.z));
}
static Matrix M_at3(Vector3 pos, float rx, float ry, float rz, float scale) {
    return MatrixMultiply(MatrixMultiply(MatrixScale(scale, scale, scale), MatrixRotateXYZ(v3(rx, ry, rz))),
                          MatrixTranslate(pos.x, pos.y, pos.z));
}

static void blob_shadow(Vector3 p, float r, int alpha) {
    prim(PR_CYL, MatrixIdentity(), p.x, 0.025f, p.z, 0, 0, 0, r, 0.01f, r, rgba(0, 0, 0, alpha), 1.0f, 0);
}

/* ------------------------------------------------------------------ */
/* Dunyo: butalar, daraxtlar, bezaklar                                 */
/* ------------------------------------------------------------------ */
typedef struct { Vector3 pos; float s; float ang; int type; Color c1, c2; } Tree;
typedef struct { Vector3 pos; float s; float ox[5], oy[5], oz[5], orad[5]; Color col[5]; int berries; } Bush;
typedef struct { Vector3 pos; float s; int type; Color c; } Decor;
typedef struct { Vector3 pos; float s; float h; } Peak;
static Tree trees[NTREE];
static Bush bushes[NBUSH];
static Decor decor[NDECOR];
static Peak peaks[16];

static void gen_world(void) {
    int i, j, tries;
    SetRandomSeed(20240611);
    for (i = 0; i < NBUSH; i++) {
        Bush *b = &bushes[i];
        int layer = i % 3, per = (NBUSH + 2) / 3;
        float ang = 2.0f * PI_F * ((float)(i / 3) / (float)per) + frange(-0.12f, 0.12f) + layer * 0.35f;
        float rad = 10.0f + layer * 6.0f + frange(-1.2f, 1.2f);
        b->pos = v3(sinf(ang) * rad, 0, cosf(ang) * rad);
        b->s = frange(0.9f, 1.2f);
        for (j = 0; j < 5; j++) {
            float a = (float)j / 5.0f * 2.0f * PI_F;
            b->ox[j] = cosf(a) * (j ? 0.75f : 0.0f) * b->s;
            b->oz[j] = sinf(a) * (j ? 0.75f : 0.0f) * b->s;
            b->oy[j] = (j ? frange(0.40f, 0.58f) : 0.55f) * b->s;
            b->orad[j] = (j ? frange(0.62f, 0.85f) : 0.95f) * b->s;
            b->col[j] = rgb(GetRandomValue(30, 62), GetRandomValue(104, 150), GetRandomValue(30, 58));
        }
        b->berries = GetRandomValue(0, 2) == 0;
    }
    for (i = 0; i < NTREE; i++) {
        Tree *t = &trees[i];
        for (tries = 0; tries < 30; tries++) {
            float a = frange(0, 2.0f * PI_F), r = i < 28 ? frange(20.0f, 40.0f) : frange(40.0f, 105.0f);
            int ok = 1;
            t->pos = v3(sinf(a) * r, 0, cosf(a) * r);
            for (j = 0; j < NBUSH; j++)
                if (Vector3Distance(t->pos, bushes[j].pos) < 4.0f) ok = 0;
            if (ok) break;
        }
        t->s = frange(0.85f, 1.6f);
        t->ang = frange(0, 6.28f);
        t->type = GetRandomValue(0, 3) == 0 ? 1 : 0;   /* 0 = qarag'ay, 1 = bargli daraxt */
        t->c1 = rgb(GetRandomValue(24, 44), GetRandomValue(78, 112), GetRandomValue(38, 60));
        t->c2 = rgb(GetRandomValue(52, 86), GetRandomValue(124, 160), GetRandomValue(40, 70));
    }
    for (i = 0; i < NDECOR; i++) {
        Decor *d = &decor[i];
        float a = frange(0, 2.0f * PI_F), r = frange(4.0f, 36.0f);
        d->pos = v3(sinf(a) * r, 0, cosf(a) * r);
        d->s = frange(0.7f, 1.3f);
        d->type = GetRandomValue(0, 5);          /* 0-1 tut, 2-4 gul, 5 tosh */
        switch (GetRandomValue(0, 3)) {
            case 0: d->c = rgb(235, 60, 60); break;
            case 1: d->c = rgb(250, 220, 60); break;
            case 2: d->c = rgb(245, 245, 250); break;
            default: d->c = rgb(190, 90, 220); break;
        }
    }
    for (i = 0; i < 16; i++) {
        float a = (float)i / 16.0f * 2.0f * PI_F + frange(-0.1f, 0.1f);
        peaks[i].pos = v3(sinf(a) * frange(210, 250), 0, cosf(a) * frange(210, 250));
        peaks[i].s = frange(38, 70);
        peaks[i].h = frange(45, 95);
    }
}

static int in_view(Vector3 p, float r, Vector3 cam, Vector3 fwd, float cos_half) {
    Vector3 v = Vector3Subtract(p, cam);
    float d = Vector3Length(v);
    if (d < r + 2.0f) return 1;
    return Vector3DotProduct(v, fwd) / d > cos_half - r / d;
}

static void draw_tree(const Tree *t) {
    Matrix M = M_at(t->pos, t->ang, t->s);
    if (t->type == 0) {
        cyl(M, 0, 0, 0, 0, 0, 0, 0.24f, 2.2f, rgb(96, 66, 42));
        cone(M, 0, 1.2f, 0, 0, 0, 0, 1.9f, 2.6f, t->c1);
        cone(M, 0, 2.7f, 0, 0, 0, 0, 1.5f, 2.4f, mixc(t->c1, t->c2, 0.35f));
        cone(M, 0, 4.1f, 0, 0, 0, 0, 1.0f, 2.2f, mixc(t->c1, t->c2, 0.6f));
    } else {
        cyl(M, 0, 0, 0, 0, 0, 0, 0.3f, 3.6f, rgb(110, 78, 50));
        sph(M, 0, 4.6f, 0, 2.3f, 1.9f, 2.3f, t->c2);
        sph(M, 1.2f, 4.1f, 0.5f, 1.5f, 1.3f, 1.5f, t->c1);
        sph(M, -1.1f, 4.2f, -0.6f, 1.6f, 1.3f, 1.6f, mixc(t->c1, t->c2, 0.5f));
    }
}

static void draw_bush(const Bush *b) {
    Matrix M = M_at(b->pos, 0, 1.0f);
    int j;
    for (j = 0; j < 5; j++) sph(M, b->ox[j], b->oy[j], b->oz[j], b->orad[j], b->orad[j] * 0.88f, b->orad[j], b->col[j]);
    if (b->berries) {
        sph(M, 0.5f * b->s, 1.2f * b->s, 0.55f * b->s, 0.1f, 0.1f, 0.1f, rgb(200, 30, 50));
        sph(M, -0.4f * b->s, 1.25f * b->s, 0.3f * b->s, 0.1f, 0.1f, 0.1f, rgb(200, 30, 50));
        sph(M, 0.1f * b->s, 1.3f * b->s, -0.5f * b->s, 0.1f, 0.1f, 0.1f, rgb(220, 50, 70));
    }
}

static void draw_decor(const Decor *d) {
    Matrix M = M_at(d->pos, 0, d->s);
    if (d->type <= 1) {
        cone(M, 0, 0, 0, 0, 0, 0.25f, 0.05f, 0.45f, rgb(60, 140, 50));
        cone(M, 0.05f, 0, 0, 0, 0, -0.25f, 0.05f, 0.4f, rgb(70, 150, 55));
        cone(M, -0.04f, 0, 0.05f, 0.2f, 0, 0, 0.05f, 0.5f, rgb(50, 125, 45));
    } else if (d->type <= 4) {
        cyl(M, 0, 0, 0, 0, 0, 0, 0.015f, 0.4f, rgb(60, 130, 50));
        sph(M, 0, 0.42f, 0, 0.09f, 0.06f, 0.09f, d->c);
        sph(M, 0, 0.44f, 0, 0.04f, 0.04f, 0.04f, rgb(250, 210, 60));
    } else {
        sph(M, 0, 0.12f, 0, 0.35f, 0.2f, 0.3f, rgb(120, 120, 124));
        sph(M, 0.3f, 0.07f, 0.1f, 0.18f, 0.12f, 0.16f, rgb(138, 138, 140));
    }
}

/* ------------------------------------------------------------------ */
/* Jonzotlar: turlari, o'lchamlari, modellari                          */
/* ------------------------------------------------------------------ */
enum { K_CHICKEN, K_CHICK, K_TURKEY, K_OSTRICH, K_GOLD, K_FOX, K_DUCK, K_BOAR, K_COUNT };
#define ASCALE 1.3f   /* jonzotlarni kattalashtirish koeffitsienti */

typedef struct {
    int points, hp, hs_ok;
    float rise_speed, up_min, up_max, up_y, lat_speed;
    Color burst;
} KindInfo;
static const KindInfo KI[K_COUNT] = {
    /* tovuq   */ {  10, 1, 1, 2.3f, 1.3f, 2.4f, 0.95f, 0.0f, { 245, 240, 225, 255 } },
    /* jo'ja   */ {  30, 1, 1, 4.2f, 0.8f, 1.5f, 1.30f, 2.2f, { 255, 226,  90, 255 } },
    /* kurka   */ {  40, 2, 1, 1.7f, 1.6f, 2.8f, 0.85f, 0.0f, { 120,  82,  52, 255 } },
    /* tuyaqush*/ {  60, 1, 1, 3.4f, 0.9f, 1.6f, 0.55f, 3.3f, {  40,  40,  46, 255 } },
    /* oltin   */ { 100, 1, 1, 5.2f, 0.6f, 1.0f, 0.95f, 1.2f, { 255, 205,  50, 255 } },
    /* tulki   */ { -30, 1, 0, 2.1f, 1.5f, 2.4f, 0.80f, 0.0f, { 235, 120,  40, 255 } },
    /* o'rdak  */ {  20, 1, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, { 120,  90,  60, 255 } },
    /* to'ng'iz*/ {  80, 8, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, {  95,  70,  55, 255 } }
};
static const int BASE_WEIGHT[6] = { 45, 25, 10, 8, 4, 0 };

typedef struct {
    float legh, bsx, bsy, bsz, nl, hr;
    Color body, wing, head, beak, comb, leg, neck;
    int fan, wattle;
} BirdStyle;
static const BirdStyle BS[5] = {
    { 0.26f, 0.36f, 0.34f, 0.48f, 0.10f, 0.17f, { 244, 240, 228, 255 }, { 226, 216, 194, 255 }, { 244, 240, 228, 255 },
      { 240, 150, 30, 255 }, { 220, 40, 40, 255 }, { 235, 160, 40, 255 }, { 244, 240, 228, 255 }, 0, 1 },
    { 0.12f, 0.19f, 0.18f, 0.23f, 0.03f, 0.12f, { 255, 226, 90, 255 }, { 250, 205, 60, 255 }, { 255, 230, 100, 255 },
      { 240, 140, 30, 255 }, { 0, 0, 0, 0 }, { 240, 150, 40, 255 }, { 255, 226, 90, 255 }, 0, 0 },
    { 0.42f, 0.55f, 0.50f, 0.70f, 0.55f, 0.15f, { 116, 78, 48, 255 }, { 92, 60, 38, 255 }, { 205, 80, 80, 255 },
      { 230, 190, 70, 255 }, { 0, 0, 0, 0 }, { 150, 120, 110, 255 }, { 190, 90, 90, 255 }, 1, 1 },
    { 1.05f, 0.50f, 0.46f, 0.68f, 1.00f, 0.15f, { 34, 34, 40, 255 }, { 236, 236, 236, 255 }, { 232, 178, 158, 255 },
      { 230, 150, 110, 255 }, { 0, 0, 0, 0 }, { 232, 178, 158, 255 }, { 232, 178, 158, 255 }, 0, 0 },
    { 0.26f, 0.36f, 0.34f, 0.48f, 0.10f, 0.17f, { 255, 200, 40, 255 }, { 255, 170, 20, 255 }, { 255, 210, 60, 255 },
      { 255, 130, 20, 255 }, { 255, 80, 30, 255 }, { 255, 170, 30, 255 }, { 255, 205, 50, 255 }, 0, 1 }
};

static float bs_by(const BirdStyle *s) { return s->legh + s->bsy * 0.85f; }
static Vector3 bs_head(const BirdStyle *s) { return v3(0, bs_by(s) + s->bsy * 0.55f + s->nl, s->bsz * 0.72f); }

/* Maqsadning urish sferalari (lokal koordinatalarda) */
static void kind_geom(int kind, Vector3 *bc, float *br, Vector3 *hc, float *hr) {
    if (kind <= K_GOLD) {
        const BirdStyle *s = &BS[kind];
        *bc = v3(0, bs_by(s), 0);
        *br = fmaxf(s->bsx, s->bsz) * 1.12f;
        *hc = bs_head(s);
        *hr = s->hr * 1.45f;
    } else if (kind == K_FOX) {
        *bc = v3(0, 0.50f, 0); *br = 0.58f; *hc = v3(0, 0.72f, 0.62f); *hr = 0.28f;
    } else if (kind == K_DUCK) {
        *bc = v3(0, 0, 0); *br = 0.46f; *hc = v3(0, 0.2f, 0.52f); *hr = 0.22f;
    } else {
        *bc = v3(0, 0.95f, 0); *br = 1.0f; *hc = v3(0, 1.0f, 1.12f); *hr = 0.55f;
    }
}

static Color tint_hurt(Color c, float hurt) { return hurt > 0 ? mixc(c, rgb(255, 60, 40), clampf(hurt * 2.5f, 0, 0.85f)) : c; }

static void draw_bird(int kind, Matrix M, float flap, float hurt, float lean) {
    const BirdStyle *s = &BS[kind];
    float by = bs_by(s), hr = s->hr, rl = fmaxf(0.018f, s->bsx * 0.06f);
    Vector3 hc = bs_head(s);
    Color body = tint_hurt(s->body, hurt), wing = tint_hurt(s->wing, hurt), head = tint_hurt(s->head, hurt);
    float em = kind == K_GOLD ? 0.35f : 0.0f;
    int i;
    (void)lean;
    for (i = -1; i <= 1; i += 2) {                                  /* oyoqlar */
        cyl(M, i * s->bsx * 0.38f, 0, 0.0f, 0, 0, 0, rl, s->legh + 0.05f, s->leg);
        cube(M, i * s->bsx * 0.38f, 0.02f, 0.06f + rl * 2.0f, 0, 0, 0, rl * 2.4f, 0.025f, rl * 7.0f, s->leg);
    }
    prim(PR_SPHERE, M, 0, by, 0, 0, 0, 0, s->bsx, s->bsy, s->bsz, body, em, 0);   /* tana */
    if (s->nl > 0.05f)                                                              /* bo'yin */
        cyl(M, 0, by + s->bsy * 0.3f, s->bsz * 0.5f, 0.12f, 0, 0, hr * 0.55f, s->nl + s->bsy * 0.45f, s->neck);
    prim(PR_SPHERE, M, hc.x, hc.y, hc.z, 0, 0, 0, hr, hr * 0.95f, hr * 1.05f, head, em, 0);   /* bosh */
    cone(M, 0, hc.y - hr * 0.15f, hc.z + hr * 0.75f, 1.5708f, 0, 0, hr * 0.42f, hr * 1.15f, s->beak);
    sph(M, hr * 0.62f, hc.y + hr * 0.22f, hc.z + hr * 0.5f, hr * 0.17f, hr * 0.17f, hr * 0.17f, rgb(10, 10, 12));
    sph(M, -hr * 0.62f, hc.y + hr * 0.22f, hc.z + hr * 0.5f, hr * 0.17f, hr * 0.17f, hr * 0.17f, rgb(10, 10, 12));
    if (s->comb.a) {
        sph(M, 0, hc.y + hr * 0.95f, hc.z - hr * 0.1f, hr * 0.2f, hr * 0.5f, hr * 0.55f, s->comb);
        sph(M, 0, hc.y + hr * 0.8f, hc.z + hr * 0.35f, hr * 0.17f, hr * 0.34f, hr * 0.3f, s->comb);
    }
    if (s->wattle) sph(M, 0, hc.y - hr * 0.75f, hc.z + hr * 0.55f, hr * 0.2f, hr * 0.38f, hr * 0.2f, rgb(210, 50, 50));
    for (i = -1; i <= 1; i += 2) {                                  /* qanotlar */
        float a = i * (0.12f + flap * 0.55f);
        sphr(M, i * s->bsx * 0.92f, by + s->bsy * 0.1f, -s->bsz * 0.05f, 0, 0, a, s->bsx * 0.16f, s->bsy * 0.78f, s->bsz * 0.78f, wing);
    }
    if (s->fan) {                                                   /* kurka dumi */
        for (i = -3; i <= 3; i++) {
            float a = i * 0.3f;
            cube(M, sinf(a) * s->bsy * 1.05f, by + s->bsy * 0.45f + cosf(a) * s->bsy * 1.05f, -s->bsz * 0.82f, 0, 0, -a,
                 s->bsx * 0.26f, s->bsy * 1.6f, 0.05f, (i & 1) ? rgb(150, 100, 60) : rgb(104, 70, 44));
        }
    } else {
        sphr(M, 0, by + s->bsy * 0.45f, -s->bsz * 0.95f, -0.7f, 0, 0, s->bsx * 0.28f, s->bsy * 0.7f, s->bsz * 0.3f, wing);
    }
}

static void draw_fox(Matrix M, float t, float hurt) {
    Color fur = tint_hurt(rgb(226, 112, 38), hurt), dark = tint_hurt(rgb(60, 40, 32), hurt), white = rgb(250, 246, 240);
    int i;
    sph(M, 0, 0.5f, -0.05f, 0.34f, 0.32f, 0.62f, fur);                      /* tana */
    sph(M, 0, 0.62f, 0.62f, 0.25f, 0.23f, 0.27f, fur);                      /* bosh */
    cone(M, 0, 0.6f, 0.9f, 1.5708f, 0, 0, 0.09f, 0.3f, dark);               /* tumshuq */
    sph(M, 0, 0.62f, 1.18f, 0.045f, 0.04f, 0.045f, rgb(10, 10, 10));
    for (i = -1; i <= 1; i += 2) {
        cone(M, i * 0.15f, 0.8f, 0.55f, 0, 0, -i * 0.15f, 0.08f, 0.26f, fur);      /* quloqlar */
        sph(M, i * 0.11f, 0.68f, 0.82f, 0.04f, 0.04f, 0.04f, rgb(10, 10, 10));
        cyl(M, i * 0.16f, 0, 0.22f, 0, 0, 0, 0.045f, 0.42f, dark);                 /* oyoqlar */
        cyl(M, i * 0.16f, 0, -0.32f, 0, 0, 0, 0.045f, 0.42f, dark);
    }
    sphr(M, 0, 0.55f + 0.04f * sinf(t * 6.0f), -0.75f, -0.9f, 0, 0, 0.17f, 0.17f, 0.55f, fur);   /* dum */
    sphr(M, 0, 0.75f, -1.18f, -0.9f, 0, 0, 0.14f, 0.14f, 0.2f, white);
}

static void draw_duck(Matrix M, float flap) {
    Color brown = rgb(132, 98, 66), green = rgb(30, 130, 70), white = rgb(240, 240, 235);
    int i;
    sph(M, 0, 0, 0, 0.26f, 0.22f, 0.46f, brown);
    sph(M, 0, 0.06f, 0.1f, 0.19f, 0.12f, 0.2f, rgb(170, 140, 104));
    sph(M, 0, 0.22f, 0.5f, 0.15f, 0.15f, 0.16f, green);
    sph(M, 0, 0.14f, 0.44f, 0.16f, 0.025f, 0.1f, white);
    cube(M, 0, 0.17f, 0.72f, 0, 0, 0, 0.09f, 0.035f, 0.15f, rgb(240, 190, 40));
    sph(M, 0.08f, 0.27f, 0.58f, 0.03f, 0.03f, 0.03f, rgb(10, 10, 10));
    sph(M, -0.08f, 0.27f, 0.58f, 0.03f, 0.03f, 0.03f, rgb(10, 10, 10));
    sphr(M, 0, 0.02f, -0.48f, 0.4f, 0, 0, 0.1f, 0.05f, 0.18f, brown);
    for (i = -1; i <= 1; i += 2) {
        float a = i * (0.15f + flap * 1.0f);
        sphr(M, i * 0.3f, 0.08f, 0.0f, 0, 0, a, 0.5f, 0.045f, 0.3f, rgb(112, 80, 54));
        sphr(M, i * 0.74f, 0.08f + flap * i * 0.0f, -0.05f, 0, 0, a * 1.2f, 0.34f, 0.04f, 0.24f, rgb(236, 236, 240));
    }
}

static void draw_boar(Matrix M, float run, float hurt) {
    Color fur = tint_hurt(rgb(88, 64, 50), hurt), dark = tint_hurt(rgb(54, 38, 32), hurt), snout = tint_hurt(rgb(160, 120, 112), hurt);
    float sw = sinf(run), cw = cosf(run), bob = 0.05f * fabsf(sw);
    int i;
    sph(M, 0, 0.95f + bob, 0, 0.62f, 0.58f, 1.0f, fur);                      /* tana */
    sph(M, 0, 0.9f + bob, 0.95f, 0.52f, 0.5f, 0.5f, fur);                    /* bosh */
    cyl(M, 0, 0.78f + bob, 1.35f, 1.5708f, 0, 0, 0.2f, 0.42f, snout);        /* tumshuq */
    sph(M, 0, 0.78f + bob, 1.78f, 0.2f, 0.18f, 0.06f, dark);
    for (i = -1; i <= 1; i += 2) {
        cone(M, i * 0.22f, 0.66f + bob, 1.5f, -0.9f, 0, -i * 0.4f, 0.05f, 0.3f, rgb(240, 236, 220));   /* tishlar */
        sph(M, i * 0.26f, 1.05f + bob, 1.28f, 0.065f, 0.065f, 0.065f, rgb(255, 40, 30));              /* ko'z */
        cone(M, i * 0.3f, 1.35f + bob, 0.85f, 0, 0, -i * 0.35f, 0.12f, 0.32f, dark);                  /* quloq */
        cyl(M, i * 0.32f, 0, 0.55f + cw * 0.25f * i, 0, 0, 0, 0.1f, 0.62f + bob, dark);               /* oyoqlar */
        cyl(M, i * 0.32f, 0, -0.55f - cw * 0.25f * i, 0, 0, 0, 0.1f, 0.62f + bob, dark);
    }
    for (i = 0; i < 6; i++)                                                 /* yelka tuklari */
        cone(M, 0, 1.45f + bob, 0.55f - i * 0.24f, -0.15f, 0, 0, 0.09f, 0.3f, dark);
    sphr(M, 0, 1.1f + bob, -1.0f, 0.8f, 0, 0, 0.05f, 0.05f, 0.3f, dark);
}

/* ------------------------------------------------------------------ */
/* O'yin holati                                                        */
/* ------------------------------------------------------------------ */
enum { ST_HIDDEN, ST_RISE, ST_UP, ST_FALL, ST_HIT };

typedef struct {
    Vector3 bush, tang;
    int state, kind, hp;
    float rise, timer, face, lat, latv, hurt, fall, phase;
} Spot;
typedef struct { int active, hit; Vector3 pos, vel; float phase, hit_t; } Flyer;
typedef struct { int active, hp; float hurt, x, z, yaw, run, zig; } Boar;
typedef struct { int active; Vector3 pos, vel; float t; } Proj;
typedef struct { Vector3 a, b; float t, dur; } Tracer;
typedef struct { Vector3 pos, vel; float life, maxlife, size, grav, em; Color col; int shape; } Part;
typedef struct { Vector3 pos; char text[24]; Color col; float life; } Pop;
typedef struct { float life; char text[96]; Color col; } Feed;

static Spot spots[NBUSH];
static Flyer fl[NFLY];
static Boar boar;
static Proj proj;
static Tracer tracers[NTRACER];
static Part parts[NPART];
static Pop pops[10];
static Feed feed[4];
static float boar_timer, fly_timer;

typedef struct { int mag, reserve; float reload, cooldown; int pellets; float spread, bloom, kick; int dmg, automatic; } Weapon;
static const Weapon WEAPONS[3] = {
    {   8,  56, 1.00f, 0.17f, 1, 0.12f, 1.00f, 1.6f, 1, 0 },   /* pistolet */
    {   4,  24, 1.90f, 0.80f, 8, 3.40f, 0.00f, 5.0f, 1, 0 },   /* miltiq   */
    {  20, 120, 1.50f, 0.085f, 1, 0.40f, 0.45f, 0.75f, 1, 1 }  /* avtomat  */
};
static const float ADS_FOV[3] = { 50.0f, 58.0f, 46.0f };

typedef struct { float rate; int cap, fox_w; float up_mult, boar_speed; int boar_dmg, boar_hp; float boar_gap; } Diff;
static const Diff DIFFS[3] = {
    { 1.20f, 3,  6, 1.30f, 5.0f, 20,  6, 20.0f },
    { 1.50f, 4, 10, 1.00f, 6.4f, 30,  8, 16.0f },
    { 1.90f, 5, 16, 0.80f, 8.2f, 40, 10, 12.0f }
};
static const Diff *D = &DIFFS[1];
static int diff_idx = 1;

enum { MT_BIRDS, MT_GOLD, MT_DUCK, MT_TURKEY, MT_OSTRICH, MT_STREAK, MT_DOUBLE, MT_BOOM, MT_SCORE,
       MT_BOAR, MT_HEADSHOT, MT_COUNT };
typedef struct { int type, target, progress, done; } Mission;
static Mission miss[NMISSIONS];
static const int MISSION_LABEL[MT_COUNT] = { S_M0, S_M1, S_M2, S_M3, S_M4, S_M5, S_M6, S_M7, S_M8, S_M9, S_M10 };

typedef struct {
    int score, hits, shots, shots_hit, streak, max_streak, headshots, hp;
    int cw, pending, dyn, wicon, hitmark_hs, missions_done, dyn_thrown;
    float sw, reload, cooldown, dyn_anim, flash, recoil, hitmark, dmg_flash, shake;
    float punch, punch_yaw, bloom, ads, bobp, fov, t, total, base_total, msg_t, kill_flash;
    int ammo[3], reserve[3];
    char msg[160];
    Color msg_col;
    int shot_kills, shot_pts, shot_fox, shot_gold, shot_hit, shot_hs, shot_boar;
} Game;
static Game G;

static Vector3 ppos;
static float yaw, pitch;
static Vector3 pvel;

static void set_msg(float secs, Color c, const char *f, ...) {
    va_list ap;
    va_start(ap, f);
    vsnprintf(G.msg, sizeof G.msg, f, ap);
    va_end(ap);
    G.msg_t = secs;
    G.msg_col = c;
}

static int mult_now(void) {
    int m = 1 + G.streak / 3;
    return m > 5 ? 5 : m;
}
static Vector3 eye(void) {
    float bob = sinf(G.bobp) * 0.035f * fminf(1.0f, Vector3Length(pvel) / 3.5f);
    return v3(ppos.x, 1.7f + bob, ppos.z);
}

static float smoothstep01(float x) { x = clampf(x, 0, 1); return x * x * (3.0f - 2.0f * x); }

static Vector3 loc2w(Vector3 o, float ang, Vector3 l) {
    float c = cosf(ang), s = sinf(ang);
    return v3(o.x + l.x * c + l.z * s, o.y + l.y, o.z - l.x * s + l.z * c);
}

static Vector3 spot_pos(const Spot *s) {
    float y = Lerp(-2.7f, KI[s->kind].up_y, smoothstep01(s->rise));
    return v3(s->bush.x + s->tang.x * s->lat, y, s->bush.z + s->tang.z * s->lat);
}

/* ---- zarrachalar va yozuvlar ---- */
static void add_part(Vector3 p, Vector3 v, float life, float size, Color c, float grav, float em, int shape) {
    int i;
    for (i = 0; i < NPART; i++)
        if (parts[i].life <= 0) {
            parts[i].pos = p; parts[i].vel = v; parts[i].life = parts[i].maxlife = life;
            parts[i].size = size; parts[i].col = c; parts[i].grav = grav; parts[i].em = em; parts[i].shape = shape;
            return;
        }
}
static void burst(Vector3 p, Color c, int n, float speed) {
    int i;
    for (i = 0; i < n; i++)
        add_part(p, v3(frange(-1, 1) * speed, frange(0.2f, 1.4f) * speed, frange(-1, 1) * speed),
                 frange(0.6f, 1.3f), frange(0.04f, 0.09f), mixc(c, rgb(255, 255, 255), frand() * 0.25f), 7.0f, 0, i & 1);
}
static void puff(Vector3 p, int n, Color c) {
    int i;
    for (i = 0; i < n; i++)
        add_part(p, v3(frange(-1, 1) * 1.2f, frange(0.3f, 1.6f), frange(-1, 1) * 1.2f), frange(0.35f, 0.7f),
                 frange(0.06f, 0.13f), c, 4.0f, 0, 0);
}
static void explosion(Vector3 p) {
    int i;
    for (i = 0; i < 70; i++)
        add_part(p, v3(frange(-1, 1) * 9.0f, frange(-0.2f, 1.2f) * 9.0f, frange(-1, 1) * 9.0f), frange(0.25f, 0.7f), frange(0.15f, 0.4f),
                 i % 3 ? rgb(255, 150, 30) : rgb(255, 230, 120), 2.0f, 0.9f, 0);
    for (i = 0; i < 40; i++)
        add_part(p, v3(frange(-1, 1) * 4.0f, frange(0.5f, 2.0f) * 3.0f, frange(-1, 1) * 4.0f), frange(0.8f, 1.7f), frange(0.3f, 0.7f),
                 rgb(70, 66, 62), -1.0f, 0, 0);
    for (i = 0; i < 30; i++)
        add_part(p, v3(frange(-1, 1) * 12.0f, frange(0.2f, 1.6f) * 8.0f, frange(-1, 1) * 12.0f), frange(0.5f, 1.2f), 0.06f,
                 rgb(110, 80, 50), 14.0f, 0, 1);
}
static void popup(Vector3 p, Color c, const char *text) {
    int i;
    for (i = 0; i < 10; i++)
        if (pops[i].life <= 0) { pops[i].pos = p; pops[i].col = c; pops[i].life = 1.2f; snprintf(pops[i].text, sizeof pops[i].text, "%s", text); return; }
}
static void feed_add(const char *text, Color c) {
    int i;
    for (i = 3; i > 0; i--) feed[i] = feed[i - 1];
    snprintf(feed[0].text, sizeof feed[0].text, "%s", text);
    feed[0].col = c; feed[0].life = 4.5f;
}
static float pan_of(Vector3 p) {
    Vector3 f = fwd_vec(yaw, 0), r = right_of(f), d = Vector3Subtract(p, eye());
    float len = Vector3Length(d);
    return len < 0.01f ? 0.5f : clampf(0.5f + 0.45f * Vector3DotProduct(Vector3Scale(d, 1.0f / len), r), 0.05f, 0.95f);
}
static float vol_of(Vector3 p, float v) { return clampf(v * (1.0f - Vector3Distance(p, eye()) / 90.0f), 0.05f, 1.0f); }
static void play_at(int id, Vector3 p, float v, float pitch_) { play(id, vol_of(p, v), pitch_, pan_of(p)); }

/* ---- vazifalar ---- */
static void gen_missions(int diff) {
    int i, j, t, ok;
    for (i = 0; i < NMISSIONS; i++) {
        do {
            t = GetRandomValue(0, MT_COUNT - 1);
            ok = 1;
            for (j = 0; j < i; j++) if (miss[j].type == t) ok = 0;
        } while (!ok);
        miss[i].type = t; miss[i].progress = 0; miss[i].done = 0;
        switch (t) {
            case MT_BIRDS:    miss[i].target = 10 + 3 * diff; break;
            case MT_GOLD:     miss[i].target = 1; break;
            case MT_DUCK:     miss[i].target = 3; break;
            case MT_TURKEY:   miss[i].target = 2; break;
            case MT_OSTRICH:  miss[i].target = 2; break;
            case MT_STREAK:   miss[i].target = 5 + diff; break;
            case MT_DOUBLE:   miss[i].target = 1; break;
            case MT_BOOM:     miss[i].target = 1; break;
            case MT_BOAR:     miss[i].target = 1; break;
            case MT_HEADSHOT: miss[i].target = 3 + diff / 2; break;
            default:          miss[i].target = 250 + 100 * diff; break;
        }
    }
}
static void mission_add(int type, int n) { int i; for (i = 0; i < NMISSIONS; i++) if (miss[i].type == type) miss[i].progress += n; }
static void mission_max(int type, int v) { int i; for (i = 0; i < NMISSIONS; i++) if (miss[i].type == type && v > miss[i].progress) miss[i].progress = v; }
static void check_missions(void) {
    int i, again;
    do {
        again = 0;
        for (i = 0; i < NMISSIONS; i++) {
            if (miss[i].type == MT_SCORE) miss[i].progress = G.score;
            if (!miss[i].done && miss[i].progress >= miss[i].target) {
                miss[i].done = 1; G.missions_done++;
                G.score += MISSION_BONUS_PTS; G.total += MISSION_BONUS_SEC; G.hp = (int)fminf(MAX_HP, G.hp + MISSION_BONUS_HP);
                set_msg(2.2f, rgb(120, 255, 140), TXT(S_MDONE), MISSION_BONUS_PTS, MISSION_BONUS_SEC);
                play(SN_CHIME, 0.9f, 1.0f, 0.5f);
                again = 1;
            }
        }
    } while (again);
}

/* ---- nishonlar geometriyasi va o'q izlash ---- */
static int tgt_geom(int tt, int idx, Vector3 *bc, float *br, Vector3 *hc, float *hr, int *hs_ok) {
    Vector3 lb, lh, o;
    float rb, rh, ang;
    int kind;
    if (tt == 0) {
        Spot *s = &spots[idx];
        if (s->state != ST_RISE && s->state != ST_UP && s->state != ST_FALL) return 0;
        if (s->rise < 0.5f) return 0;
        kind = s->kind; o = spot_pos(s); ang = s->face;
    } else if (tt == 1) {
        Flyer *f = &fl[idx];
        if (!f->active || f->hit) return 0;
        kind = K_DUCK; o = f->pos; ang = atan2f(f->vel.x, f->vel.z);
    } else {
        if (!boar.active) return 0;
        kind = K_BOAR; o = v3(boar.x, 0, boar.z); ang = boar.yaw;
    }
    kind_geom(kind, &lb, &rb, &lh, &rh);
    if (kind != K_BOAR) {
        float sc = kind == K_DUCK ? 1.5f : ASCALE;
        lb = Vector3Scale(lb, sc); lh = Vector3Scale(lh, sc); rb *= sc; rh *= sc;
    }
    *bc = loc2w(o, ang, lb); *hc = loc2w(o, ang, lh); *br = rb; *hr = rh; *hs_ok = KI[kind].hs_ok;
    return 1;
}

static int trace(Vector3 o, Vector3 d, int *rtt, int *ridx, int *rhead, float *rdist) {
    Ray ray = { o, d };
    float best = 160.0f;
    int found = 0, tt, i, n;
    for (tt = 0; tt < 3; tt++) {
        n = tt == 0 ? NBUSH : (tt == 1 ? NFLY : 1);
        for (i = 0; i < n; i++) {
            Vector3 bc, hc;
            float br, hr, db = 1e9f, dh = 1e9f;
            int hs_ok;
            RayCollision c1, c2;
            if (!tgt_geom(tt, i, &bc, &br, &hc, &hr, &hs_ok)) continue;
            c1 = GetRayCollisionSphere(ray, bc, br);
            c2 = GetRayCollisionSphere(ray, hc, hr);
            if (c1.hit) db = c1.distance;
            if (c2.hit) dh = c2.distance;
            if (fminf(db, dh) < best) {
                best = fminf(db, dh);
                *rtt = tt; *ridx = i; *rdist = best;
                *rhead = hs_ok && c2.hit && dh <= db + 0.12f;
                found = 1;
            }
        }
    }
    return found;
}

/* ---- ochko va effektlar ---- */
static void begin_shot(int wicon) {
    G.shot_kills = G.shot_pts = G.shot_fox = G.shot_gold = G.shot_hit = G.shot_hs = G.shot_boar = 0;
    G.wicon = wicon;
}

static void register_kill(int kind, Vector3 pos, int mult, int hs) {
    const KindInfo *ki = &KI[kind];
    int pts;
    char buf[48];
    if (kind == K_FOX) {
        G.score += ki->points;
        if (G.score < 0) G.score = 0;
        G.shot_fox = 1;
        snprintf(buf, sizeof buf, "%d", ki->points);
        popup(pos, rgb(255, 150, 60), buf);
        burst(pos, ki->burst, 16, 4.0f);
        feed_add(fmt("%s  >  %s  %d", TXT(S_W0 + G.wicon), TXT(S_A0 + kind), ki->points), rgb(255, 170, 70));
        set_msg(1.3f, rgb(255, 170, 70), TXT(S_FOX), ki->points);
        play_at(SN_YELP, pos, 1.0f, 1.0f);
        return;
    }
    pts = ki->points * mult * (hs ? 2 : 1);
    G.score += pts; G.hits++; G.shot_kills += 1; G.shot_pts += pts;
    if (kind == K_GOLD) G.shot_gold = 1;
    if (kind == K_BOAR) G.shot_boar = 1;
    if (hs) { G.shot_hs = 1; G.headshots++; mission_add(MT_HEADSHOT, 1); }
    snprintf(buf, sizeof buf, "%s+%d", hs ? "HS " : "", pts);
    popup(pos, hs ? rgb(255, 80, 70) : rgb(255, 230, 90), buf);
    burst(pos, ki->burst, kind == K_BOAR ? 34 : 20, kind == K_BOAR ? 5.5f : 4.0f);
    feed_add(fmt("%s  >  %s  +%d%s", TXT(S_W0 + G.wicon), TXT(S_A0 + kind), pts, hs ? "  HS" : ""), hs ? rgb(255, 100, 90) : rgb(255, 255, 255));
    mission_add(MT_BIRDS, 1);
    if (kind == K_GOLD) mission_add(MT_GOLD, 1);
    if (kind == K_DUCK) mission_add(MT_DUCK, 1);
    if (kind == K_TURKEY) mission_add(MT_TURKEY, 1);
    if (kind == K_OSTRICH) mission_add(MT_OSTRICH, 1);
    if (kind == K_BOAR) mission_add(MT_BOAR, 1);
    if (kind == K_DUCK) play_at(SN_QUACK, pos, 0.9f, frange(0.9f, 1.15f));
    else if (kind == K_BOAR) play_at(SN_BOAR, pos, 1.0f, 1.5f);
    else play_at(SN_SQUAWK, pos, 0.9f, kind == K_CHICK ? 1.6f : kind == K_OSTRICH ? 0.7f : frange(0.9f, 1.2f));
}

static void damage_spot(int i, int dmg, int mult, int hs) {
    Spot *s = &spots[i];
    Vector3 p = loc2w(spot_pos(s), s->face, v3(0, 0.8f, 0));
    G.shot_hit = 1;
    s->hp -= dmg * (hs ? 2 : 1);
    if (s->hp > 0) { s->hurt = 0.3f; burst(p, KI[s->kind].burst, 6, 2.5f); if (hs) G.shot_hs = 1; return; }
    s->state = ST_HIT; s->fall = 0;
    register_kill(s->kind, p, mult, hs);
}
static void damage_flyer(int i, int mult, int hs) {
    Flyer *f = &fl[i];
    G.shot_hit = 1;
    f->hit = 1; f->hit_t = 0; f->vel.y = -1.0f;
    register_kill(K_DUCK, f->pos, mult, hs);
}
static void damage_boar(int dmg, int mult, int hs) {
    Vector3 p = loc2w(v3(boar.x, 0, boar.z), boar.yaw, v3(0, 1.1f, 1.0f));
    G.shot_hit = 1;
    boar.hurt = 0.25f;
    boar.hp -= dmg * (hs ? 2 : 1);
    if (boar.hp > 0) { burst(p, rgb(200, 40, 30), 8, 3.0f); if (hs) G.shot_hs = 1; play_at(SN_BOAR, p, 0.6f, 1.9f); return; }
    boar.active = 0;
    boar_timer = D->boar_gap + frange(0, 6);
    register_kill(K_BOAR, p, mult, hs);
}
static void apply_hit(int tt, int idx, int dmg, int mult, int hs) {
    if (tt == 0) damage_spot(idx, dmg, mult, hs);
    else if (tt == 1) damage_flyer(idx, mult, hs);
    else damage_boar(dmg, mult, hs);
}

static void end_shot_messages(int is_blast) {
    if (G.shot_kills > 0 && !G.shot_fox) {
        if (G.shot_boar)      set_msg(2.0f, rgb(255, 220, 90), TXT(S_BOARDOWN), G.shot_pts);
        else if (G.shot_hs)   set_msg(1.1f, rgb(255, 90, 80), TXT(S_HEADSHOT), G.shot_pts);
        else if (is_blast)    set_msg(1.2f, rgb(255, 190, 70), TXT(S_BOOM), G.shot_pts);
        else if (G.shot_gold) set_msg(1.4f, rgb(255, 215, 60), TXT(S_GOLD), G.shot_pts);
    }
}

/* ---- otish ---- */
static Vector3 aim_dir(float spread_deg) {
    Vector3 f = fwd_vec(yaw + G.punch_yaw, pitch + G.punch), r = right_of(f), u = Vector3CrossProduct(r, f);
    float a = frange(0, 2.0f * PI_F), rr = tanf(spread_deg * DEG2RAD) * sqrtf(frand());
    return Vector3Normalize(Vector3Add(f, Vector3Add(Vector3Scale(r, cosf(a) * rr), Vector3Scale(u, sinf(a) * rr))));
}

static void add_tracer(Vector3 a, Vector3 b) {
    int i;
    for (i = 0; i < NTRACER; i++)
        if (tracers[i].t >= tracers[i].dur) { tracers[i].a = a; tracers[i].b = b; tracers[i].t = 0; tracers[i].dur = fmaxf(0.04f, Vector3Distance(a, b) / 260.0f); return; }
}

static void start_reload(void) {
    if (G.reload > 0 || G.sw > 0 || G.ammo[G.cw] >= WEAPONS[G.cw].mag) return;
    if (G.reserve[G.cw] <= 0) { set_msg(1.0f, rgb(255, 120, 90), "%s", TXT(S_NOAMMO)); return; }
    G.reload = WEAPONS[G.cw].reload;
    set_msg(WEAPONS[G.cw].reload, rgb(255, 220, 110), "%s", TXT(S_RELOADING));
    play(SN_RELOAD, 0.8f, 1.0f, 0.5f);
}

static int moving_fast(void) { return Vector3Length(pvel) > 1.0f; }

static void fire_weapon(void) {
    const Weapon *w = &WEAPONS[G.cw];
    int p, mult = mult_now();
    float spread = w->spread + G.bloom + (moving_fast() ? 0.5f : 0.0f);
    Vector3 o = eye(), f0 = fwd_vec(yaw, pitch), r0 = right_of(f0);
    Vector3 muzzle = Vector3Add(o, Vector3Add(Vector3Scale(f0, 0.8f), Vector3Add(Vector3Scale(r0, 0.17f), v3(0, -0.13f, 0))));
    if (G.ads > 0.5f) spread *= 0.45f;
    G.ammo[G.cw]--; G.shots++; G.flash = 0.07f; G.cooldown = w->cooldown; G.recoil = 1.0f;
    begin_shot(G.cw);
    for (p = 0; p < w->pellets; p++) {
        Vector3 d = aim_dir(spread), end;
        int tt = 0, idx = 0, head = 0;
        float dist;
        if (trace(o, d, &tt, &idx, &head, &dist)) {
            end = Vector3Add(o, Vector3Scale(d, dist));
            apply_hit(tt, idx, w->dmg, mult, head && w->pellets == 1);
        } else if (d.y < -0.001f && o.y / -d.y < 140.0f) {
            end = Vector3Add(o, Vector3Scale(d, o.y / -d.y));
            puff(end, w->pellets > 1 ? 2 : 5, rgb(150, 130, 100));
        } else end = Vector3Add(o, Vector3Scale(d, 120.0f));
        if (p < 3) add_tracer(muzzle, end);
    }
    if (G.shot_hit) {
        G.shots_hit++;
        G.hitmark = 0.18f; G.hitmark_hs = G.shot_hs;
        if (G.shot_fox) G.streak = 0;
        else { G.streak++; if (G.streak > G.max_streak) G.max_streak = G.streak; }
        play(G.shot_hs ? SN_HEAD : SN_HIT, 0.7f, 1.0f, 0.5f);
    } else G.streak = 0;
    end_shot_messages(0);
    if (w->pellets > 1 && G.shot_kills >= 2) mission_add(MT_DOUBLE, 1);
    mission_max(MT_STREAK, G.streak);
    G.punch += w->kick * DEG2RAD;
    G.punch_yaw += frange(-0.35f, 0.35f) * w->kick * DEG2RAD;
    G.bloom = fminf(4.0f, G.bloom + w->bloom);
    play(G.cw == 0 ? SN_PISTOL : G.cw == 1 ? SN_SHOTGUN : SN_SMG, 0.85f, frange(0.95f, 1.06f), 0.5f);
    check_missions();
}

static void explode_at(Vector3 p) {
    int tt, i, n, mult = mult_now();
    explosion(p);
    play_at(SN_BOOM, p, 1.0f, 1.0f);
    G.shake = 0.5f;
    begin_shot(3);
    for (tt = 0; tt < 3; tt++) {
        n = tt == 0 ? NBUSH : (tt == 1 ? NFLY : 1);
        for (i = 0; i < n; i++) {
            Vector3 bc, hc;
            float br, hr;
            int hs_ok;
            if (tgt_geom(tt, i, &bc, &br, &hc, &hr, &hs_ok) && Vector3Distance(bc, p) < 7.0f + br)
                apply_hit(tt, i, tt == 2 ? 5 : 3, mult, 0);
        }
    }
    if (G.shot_hit && !G.shot_fox) { G.streak++; if (G.streak > G.max_streak) G.max_streak = G.streak; }
    else if (G.shot_fox) G.streak = 0;
    end_shot_messages(1);
    if (G.shot_kills >= 3) mission_add(MT_BOOM, 1);
    mission_max(MT_STREAK, G.streak);
    check_missions();
}

static void throw_dynamite(void) {
    if (G.dyn <= 0) { set_msg(1.0f, rgb(255, 120, 90), "%s", TXT(S_NODYN)); return; }
    G.dyn--;
    G.dyn_anim = 0.32f;
    G.cooldown = 1.0f;
    play(SN_WHOOSH, 0.6f, 1.0f, 0.5f);
}

static void switch_weapon(int n) {
    if (n < 0 || n > 2 || n == G.cw || G.sw > 0 || G.dyn_anim > 0) return;
    G.pending = n; G.sw = 0.4f;
    play(SN_CLICK, 0.5f, 0.8f, 0.5f);
}

/* ------------------------------------------------------------------ */
/* Dunyoni yangilash                                                   */
/* ------------------------------------------------------------------ */
static int pick_kind(void) {
    int w[6], total = 0, i, r;
    for (i = 0; i < 6; i++) w[i] = BASE_WEIGHT[i];
    w[K_FOX] = D->fox_w;
    for (i = 0; i < 6; i++) total += w[i];
    r = GetRandomValue(0, total - 1);
    for (i = 0; i < 6; i++) { if (r < w[i]) return i; r -= w[i]; }
    return K_CHICKEN;
}

static void init_spots(void) {
    int i;
    memset(spots, 0, sizeof spots);
    for (i = 0; i < NBUSH; i++) {
        Vector3 rad = Vector3Normalize(v3(bushes[i].pos.x, 0, bushes[i].pos.z));
        spots[i].bush = bushes[i].pos;
        spots[i].tang = v3(rad.z, 0, -rad.x);
    }
}

static void spawn_spot(void) {
    int tries, vis = 0, i, cap = D->cap + (int)(G.t / 20.0f);
    float rate = D->rate + G.t * 0.012f;
    for (i = 0; i < NBUSH; i++) if (spots[i].state != ST_HIDDEN) vis++;
    if (vis >= cap || frand() > rate * GetFrameTime()) return;
    for (tries = 0; tries < 25; tries++) {
        Spot *s = &spots[GetRandomValue(0, NBUSH - 1)];
        Vector3 f = fwd_vec(yaw, 0), to;
        float dd;
        if (s->state != ST_HIDDEN) continue;
        to = Vector3Subtract(s->bush, ppos);
        dd = Vector3Length(to);
        if (frand() < 0.8f && Vector3DotProduct(Vector3Scale(to, 1.0f / dd), f) < 0.3f) continue;   /* ko'proq qarayotgan tomonda */
        s->kind = pick_kind();
        s->state = ST_RISE; s->rise = 0; s->hp = KI[s->kind].hp; s->hurt = 0; s->lat = 0;
        s->face = atan2f(ppos.x - s->bush.x, ppos.z - s->bush.z) + frange(-0.9f, 0.9f);
        s->latv = KI[s->kind].lat_speed * (GetRandomValue(0, 1) ? 1.0f : -1.0f);
        s->phase = frange(0, 6.28f);
        return;
    }
}

static void update_world(float dt) {
    int i;
    Vector3 pc = v3(ppos.x, 0, ppos.z);

    for (i = 0; i < NBUSH; i++) {
        Spot *s = &spots[i];
        const KindInfo *ki = &KI[s->kind];
        if (s->hurt > 0) s->hurt -= dt;
        switch (s->state) {
            case ST_RISE:
                s->rise += ki->rise_speed * dt;
                if (s->rise >= 1.0f) { s->rise = 1.0f; s->state = ST_UP; s->timer = frange(ki->up_min, ki->up_max) * D->up_mult; }
                break;
            case ST_UP:
                s->timer -= dt;
                s->lat += s->latv * dt;
                if (s->lat > 2.4f) { s->lat = 2.4f; s->latv = -s->latv; }
                if (s->lat < -2.4f) { s->lat = -2.4f; s->latv = -s->latv; }
                if (s->kind == K_GOLD && frand() < dt * 30.0f) {
                    Vector3 p = spot_pos(s);
                    add_part(v3(p.x + frange(-0.5f, 0.5f), p.y + frange(0.6f, 1.6f), p.z + frange(-0.5f, 0.5f)), v3(0, 0.6f, 0), 0.7f, 0.05f, rgb(255, 235, 120), 0, 1.0f, 0);
                }
                if (s->timer <= 0) s->state = ST_FALL;
                break;
            case ST_FALL:
                s->rise -= ki->rise_speed * 0.7f * dt;
                if (s->rise <= 0) { s->rise = 0; s->state = ST_HIDDEN; }
                break;
            case ST_HIT:
                s->fall += dt;
                s->rise -= 2.2f * dt;
                if (s->rise <= 0) { s->rise = 0; s->state = ST_HIDDEN; }
                break;
            default: break;
        }
    }
    spawn_spot();

    /* o'rdaklar */
    fly_timer -= dt;
    if (fly_timer <= 0) {
        fly_timer = frange(3.5f, 7.0f);
        for (i = 0; i < NFLY; i++)
            if (!fl[i].active) {
                float a = frange(0, 2.0f * PI_F), sp = frange(10.0f, 15.0f);
                Vector3 start = v3(sinf(a) * 62.0f, frange(9.0f, 16.0f), cosf(a) * 62.0f);
                Vector3 target = v3(ppos.x + frange(-22, 22), 0, ppos.z + frange(-22, 22));
                Vector3 dir = Vector3Normalize(v3(target.x - start.x, 0, target.z - start.z));
                fl[i].active = 1; fl[i].hit = 0; fl[i].pos = start; fl[i].vel = Vector3Scale(dir, sp); fl[i].phase = frange(0, 6.28f);
                break;
            }
    }
    for (i = 0; i < NFLY; i++) {
        Flyer *f = &fl[i];
        if (!f->active) continue;
        if (f->hit) {
            f->hit_t += dt; f->vel.y -= 16.0f * dt;
            f->pos = Vector3Add(f->pos, Vector3Scale(f->vel, dt));
            if (f->pos.y < 0.3f) { f->active = 0; puff(f->pos, 8, rgb(150, 130, 100)); }
        } else {
            f->phase += dt * 9.0f;
            f->pos = Vector3Add(f->pos, Vector3Scale(f->vel, dt));
            if (frand() < dt * 0.25f) play_at(SN_QUACK, f->pos, 0.6f, frange(0.9f, 1.2f));
            if (Vector3Distance(f->pos, pc) > 82.0f && Vector3DotProduct(f->vel, Vector3Subtract(f->pos, pc)) > 0) f->active = 0;
        }
    }

    /* yovvoyi to'ng'iz */
    if (boar.active) {
        Vector3 to = v3(ppos.x - boar.x, 0, ppos.z - boar.z);
        float dist = Vector3Length(to);
        Vector3 dir = Vector3Scale(to, 1.0f / fmaxf(dist, 0.01f)), side = v3(dir.z, 0, -dir.x);
        boar.zig += dt * 2.2f;
        boar.run += dt * 13.0f;
        if (boar.hurt > 0) boar.hurt -= dt;
        boar.x += dir.x * D->boar_speed * dt + side.x * cosf(boar.zig) * 1.3f * dt;
        boar.z += dir.z * D->boar_speed * dt + side.z * cosf(boar.zig) * 1.3f * dt;
        boar.yaw = atan2f(dir.x, dir.z);
        if (frand() < dt * 0.6f) play_at(SN_BOAR, v3(boar.x, 1, boar.z), 0.7f, frange(0.9f, 1.1f));
        if (dist < 2.4f) {
            boar.active = 0;
            boar_timer = D->boar_gap + frange(0, 6);
            G.hp -= D->boar_dmg; G.dmg_flash = 0.7f; G.shake = 0.7f; G.streak = 0;
            set_msg(2.0f, rgb(255, 110, 90), TXT(S_DAMAGE), D->boar_dmg);
            play(SN_HURT, 1.0f, 1.0f, 0.5f);
        }
    } else {
        boar_timer -= dt;
        if (boar_timer <= 0) {
            float a = frange(0, 2.0f * PI_F);
            boar.active = 1; boar.hp = D->boar_hp; boar.hurt = 0; boar.zig = frange(0, 6);
            boar.x = ppos.x + sinf(a) * 46.0f; boar.z = ppos.z + cosf(a) * 46.0f;
            set_msg(3.0f, rgb(255, 90, 70), "%s", TXT(S_BOAR));
            play(SN_BOAR, 1.0f, 0.8f, 0.5f);
        }
    }

    /* dinamit */
    if (proj.active) {
        proj.t += dt;
        proj.vel.y -= 17.0f * dt;
        proj.pos = Vector3Add(proj.pos, Vector3Scale(proj.vel, dt));
        if (frand() < 0.9f) add_part(proj.pos, v3(frange(-0.3f, 0.3f), 0.5f, frange(-0.3f, 0.3f)), 0.3f, 0.05f, rgb(255, 190, 60), 0, 1.0f, 0);
        if (proj.pos.y < 0.15f || proj.t > 2.4f) { proj.active = 0; explode_at(v3(proj.pos.x, fmaxf(proj.pos.y, 0.3f), proj.pos.z)); }
    }

    for (i = 0; i < NPART; i++)
        if (parts[i].life > 0) {
            parts[i].life -= dt;
            parts[i].vel.y -= parts[i].grav * dt;
            parts[i].pos = Vector3Add(parts[i].pos, Vector3Scale(parts[i].vel, dt));
            if (parts[i].pos.y < 0.03f && parts[i].grav > 0) { parts[i].pos.y = 0.03f; parts[i].vel = Vector3Scale(parts[i].vel, 0.3f); }
        }
    for (i = 0; i < NTRACER; i++) if (tracers[i].t < tracers[i].dur) tracers[i].t += dt;
    for (i = 0; i < 10; i++) if (pops[i].life > 0) pops[i].life -= dt;
    for (i = 0; i < 4; i++) if (feed[i].life > 0) feed[i].life -= dt;
    if (frand() < dt * 0.35f) play(SN_CHIRP, 0.18f, frange(0.8f, 1.4f), frange(0.1f, 0.9f));   /* fon: qushlar sayrashi */
}

/* ------------------------------------------------------------------ */
/* O'yinchi va kiritish                                                */
/* ------------------------------------------------------------------ */
typedef struct {
    float dx, dy, mx, mz;
    int fire_pressed, fire_down, ads, reload, dyn, run, wheel;
    int sw[3];
} Input;

static int ignore_mouse = 4;

static Input read_input(void) {
    Input in;
    Vector2 md = GetMouseDelta();
    memset(&in, 0, sizeof in);
    if (ignore_mouse > 0) { ignore_mouse--; md.x = md.y = 0; }   /* kursor yashirilganda sakrashni oldini olish */
    in.dx = md.x; in.dy = md.y;
    in.mx = (float)(IsKeyDown(KEY_D) - IsKeyDown(KEY_A));
    in.mz = (float)(IsKeyDown(KEY_W) - IsKeyDown(KEY_S));
    in.fire_pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    in.fire_down = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    in.ads = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
    in.reload = IsKeyPressed(KEY_R);
    in.dyn = IsKeyPressed(KEY_G);
    in.run = IsKeyDown(KEY_LEFT_SHIFT);
    in.wheel = (int)GetMouseWheelMove();
    in.sw[0] = IsKeyPressed(KEY_ONE); in.sw[1] = IsKeyPressed(KEY_TWO); in.sw[2] = IsKeyPressed(KEY_THREE);
    return in;
}

static void spawn_dynamite(void) {
    Vector3 f = fwd_vec(yaw + G.punch_yaw, pitch + G.punch + 0.1f);
    proj.active = 1; proj.t = 0;
    proj.pos = Vector3Add(eye(), Vector3Scale(f, 0.6f));
    proj.vel = Vector3Scale(f, 19.0f);
    proj.vel.y += 2.5f;
}

static void update_player(float dt, const Input *in) {
    const Weapon *w;
    Vector3 f, r, wish;
    float sens, speed, ads_fov, rl;
    int want;

    sens = 0.0021f * (G.fov / 72.0f);
    yaw -= in->dx * sens;
    pitch = clampf(pitch - in->dy * sens, -1.45f, 1.45f);

    f = fwd_vec(yaw, 0); r = right_of(f);
    wish = Vector3Add(Vector3Scale(f, in->mz), Vector3Scale(r, in->mx));
    if (Vector3Length(wish) > 0.01f) wish = Vector3Normalize(wish);
    speed = (in->run ? 6.4f : 4.0f) * (G.ads > 0.5f ? 0.5f : 1.0f);
    pvel = Vector3Lerp(pvel, Vector3Scale(wish, speed), clampf(dt * 10.0f, 0, 1));
    ppos = Vector3Add(ppos, Vector3Scale(pvel, dt));
    if (Vector3Length(ppos) > 6.0f) ppos = Vector3Scale(Vector3Normalize(ppos), 6.0f);
    G.bobp += Vector3Length(pvel) * dt * 2.3f;

    /* qurol harakatlari */
    if (in->sw[0]) switch_weapon(0);
    if (in->sw[1]) switch_weapon(1);
    if (in->sw[2]) switch_weapon(2);
    if (in->wheel > 0) switch_weapon((G.cw + 1) % 3);
    if (in->wheel < 0) switch_weapon((G.cw + 2) % 3);
    if (in->reload) start_reload();
    if (in->dyn && G.cooldown <= 0 && G.dyn_anim <= 0 && G.sw <= 0) throw_dynamite();

    w = &WEAPONS[G.cw];
    want = w->automatic ? in->fire_down : in->fire_pressed;
    if (want && G.sw <= 0 && G.reload <= 0 && G.cooldown <= 0 && G.dyn_anim <= 0) {
        if (G.ammo[G.cw] <= 0) {
            if (G.reserve[G.cw] > 0) start_reload();
            else { play(SN_CLICK, 0.6f, 1.0f, 0.5f); set_msg(1.0f, rgb(255, 120, 90), "%s", TXT(S_NOAMMO)); G.cooldown = 0.3f; }
        } else fire_weapon();
    }

    /* zoom (nishonga olish) */
    ads_fov = ADS_FOV[G.cw];
    G.ads += (((in->ads && G.reload <= 0 && G.sw <= 0) ? 1.0f : 0.0f) - G.ads) * clampf(dt * 12.0f, 0, 1);
    G.fov = Lerp(72.0f, ads_fov, G.ads);

    /* taymerlar */
    G.cooldown -= dt; G.flash -= dt; G.hitmark -= dt; G.dmg_flash -= dt; G.shake -= dt; G.kill_flash -= dt;
    G.recoil = fmaxf(0, G.recoil - dt * 7.0f);
    G.bloom = fmaxf(0, G.bloom - dt * 5.0f);
    G.punch *= expf(-dt * 7.0f);
    G.punch_yaw *= expf(-dt * 7.0f);
    if (G.msg_t > 0) G.msg_t -= dt;
    if (G.sw > 0) {
        G.sw -= dt;
        if (G.sw < 0.2f && G.pending != G.cw) { G.cw = G.pending; G.reload = 0; }
    }
    if (G.reload > 0) {
        G.reload -= dt;
        if (G.reload <= 0) {
            int need = WEAPONS[G.cw].mag - G.ammo[G.cw];
            int take = need < G.reserve[G.cw] ? need : G.reserve[G.cw];
            G.ammo[G.cw] += take; G.reserve[G.cw] -= take;
        }
    }
    rl = G.dyn_anim;
    if (rl > 0) {
        G.dyn_anim -= dt;
        if (G.dyn_anim <= 0) spawn_dynamite();
    }
}

/* ------------------------------------------------------------------ */
/* 3D chizish                                                          */
/* ------------------------------------------------------------------ */
static Camera3D make_camera(void) {
    Camera3D cam;
    Vector3 p = eye(), f = fwd_vec(yaw + G.punch_yaw, pitch + G.punch);
    if (G.shake > 0) {
        float k = G.shake * 0.12f;
        p = Vector3Add(p, v3(frange(-k, k), frange(-k, k), frange(-k, k)));
    }
    cam.position = p;
    cam.target = Vector3Add(p, f);
    cam.up = v3(0, 1, 0);
    cam.fovy = G.fov;
    cam.projection = CAMERA_PERSPECTIVE;
    return cam;
}

static void draw_world3d(const Camera3D *cam) {
    Vector3 fwd = Vector3Normalize(Vector3Subtract(cam->target, cam->position));
    float hh = atanf(tanf(cam->fovy * DEG2RAD * 0.5f) * 1.78f) + 0.18f, cos_half;
    float tm = (float)GetTime();
    int i;
    static const float CL[10][4] = {
        { 40, 70, 120, 1.0f }, { -90, 82, 60, 1.3f }, { 130, 64, -70, 1.1f }, { -30, 90, -140, 1.4f }, { 200, 76, 80, 1.2f },
        { -170, 70, -30, 1.0f }, { 20, 96, 190, 1.5f }, { -120, 80, 140, 1.2f }, { 90, 72, -170, 1.1f }, { 160, 88, -20, 1.3f } };
    if (hh > 1.5f) hh = 1.5f;
    cos_half = cosf(hh);

    SetShaderValue(skysh, loc_sky_view, &cam->position, SHADER_UNIFORM_VEC3);
    SetShaderValue(lit, loc_view, &cam->position, SHADER_UNIFORM_VEC3);
    cur_em = cur_ground = -1;

    rlDisableBackfaceCulling();
    rlDisableDepthMask();
    DrawMesh(pm[PR_SPHERE], skymat, MatrixMultiply(MatrixScale(700, 700, 700), MatrixTranslate(cam->position.x, cam->position.y, cam->position.z)));
    rlEnableDepthMask();
    rlEnableBackfaceCulling();

    prim(PR_PLANE, MatrixIdentity(), 0, 0, 0, 0, 0, 0, 800, 1, 800, rgb(84, 136, 56), 0, 1.0f);

    for (i = 0; i < 16; i++) {                                   /* uzoq tog'lar */
        Matrix M = M_at(peaks[i].pos, 0, 1.0f);
        cone(M, 0, -4, 0, 0, 0, 0, peaks[i].s, peaks[i].h, rgb(96, 112, 136));
        cone(M, 0, -4 + peaks[i].h * 0.71f, 0, 0, 0, 0, peaks[i].s * 0.31f, peaks[i].h * 0.31f, rgb(240, 244, 250));
    }
    for (i = 0; i < 10; i++) {                                   /* bulutlar */
        float a = tm * 0.006f, c = cosf(a), s = sinf(a);
        float x = CL[i][0] * c + CL[i][2] * s, z = -CL[i][0] * s + CL[i][2] * c, k = CL[i][3];
        Matrix M = M_at(v3(x, CL[i][1], z), a, k);
        sphe(M, 0, 0, 0, 14, 4.5f, 8, rgb(255, 255, 255), 0.85f);
        sphe(M, 9, -0.6f, 1, 9, 3.6f, 6, rgb(250, 250, 255), 0.85f);
        sphe(M, -9, -0.8f, -1, 10, 3.4f, 6, rgb(246, 248, 255), 0.85f);
        sphe(M, 2, 1.8f, 0, 8, 3.2f, 5, rgb(255, 255, 255), 0.85f);
    }

    for (i = 0; i < NBUSH; i++)                                  /* soyalar */
        if (in_view(bushes[i].pos, 3, cam->position, fwd, cos_half)) blob_shadow(bushes[i].pos, 1.8f * bushes[i].s, 70);
    for (i = 0; i < NTREE; i++)
        if (Vector3Distance(trees[i].pos, cam->position) < 70 && in_view(trees[i].pos, 4, cam->position, fwd, cos_half))
            blob_shadow(trees[i].pos, 1.6f * trees[i].s, 60);

    for (i = 0; i < NTREE; i++)
        if (Vector3Distance(trees[i].pos, cam->position) < 150 && in_view(trees[i].pos, 5, cam->position, fwd, cos_half)) draw_tree(&trees[i]);
    for (i = 0; i < NBUSH; i++)
        if (in_view(bushes[i].pos, 3, cam->position, fwd, cos_half)) draw_bush(&bushes[i]);
    for (i = 0; i < NDECOR; i++)
        if (Vector3Distance(decor[i].pos, cam->position) < 42 && in_view(decor[i].pos, 1, cam->position, fwd, cos_half)) draw_decor(&decor[i]);

    for (i = 0; i < NBUSH; i++) {                                /* butalardan chiqqan jonzotlar */
        Spot *s = &spots[i];
        Vector3 p;
        float flap, tilt = 0;
        Matrix M;
        if (s->state == ST_HIDDEN) continue;
        p = spot_pos(s);
        if (p.y < -2.0f) continue;
        if (s->state == ST_HIT) tilt = clampf(s->fall * 3.5f, 0, 1.3f);
        flap = s->state == ST_UP ? 0.15f * sinf(tm * 14.0f + s->phase) : 0.9f * sinf(tm * 24.0f + s->phase);
        M = MatrixMultiply(MatrixMultiply(MatrixMultiply(MatrixScale(ASCALE, ASCALE, ASCALE), MatrixRotateX(-tilt)), MatrixRotateY(s->face)), MatrixTranslate(p.x, p.y, p.z));
        if (s->kind <= K_GOLD) draw_bird(s->kind, M, flap, s->hurt, 0);
        else draw_fox(M, tm, s->hurt);
    }
    for (i = 0; i < NFLY; i++) {                                 /* uchuvchi o'rdaklar */
        Flyer *f = &fl[i];
        float ang, roll;
        Matrix M;
        if (!f->active) continue;
        ang = atan2f(f->vel.x, f->vel.z);
        roll = f->hit ? f->hit_t * 9.0f : 0.25f * sinf(f->phase * 0.35f);
        M = MatrixMultiply(MatrixMultiply(MatrixMultiply(MatrixScale(1.5f, 1.5f, 1.5f), MatrixRotateZ(roll)), MatrixRotateY(ang)), MatrixTranslate(f->pos.x, f->pos.y + 0.3f * sinf(f->phase * 0.5f), f->pos.z));
        draw_duck(M, f->hit ? 0.2f : sinf(f->phase));
        blob_shadow(v3(f->pos.x, 0, f->pos.z), 0.7f, 40);
    }
    if (boar.active) {                                           /* to'ng'iz */
        Matrix M = M_at(v3(boar.x, 0, boar.z), boar.yaw, 1.0f);
        blob_shadow(v3(boar.x, 0, boar.z), 1.4f, 90);
        draw_boar(M, boar.run, boar.hurt);
    }
    if (proj.active) {                                           /* dinamit uchib kelmoqda */
        Matrix B = basis_dir(proj.pos, Vector3Add(proj.vel, v3(0, 0.001f, 0)));
        prim(PR_CUBE, B, 0, 0, 0, 0, 0, 0, 0.09f, 0.09f, 0.34f, rgb(200, 30, 30), 0, 0);
        prim(PR_SPHERE, B, 0, 0, -0.2f, 0, 0, 0, 0.06f, 0.06f, 0.06f, rgb(255, 210, 80), 1.0f, 0);
    }

    for (i = 0; i < NTRACER; i++)                                /* o'q izlari */
        if (tracers[i].t < tracers[i].dur) {
            Vector3 d = Vector3Subtract(tracers[i].b, tracers[i].a), nd = Vector3Normalize(d);
            float len = Vector3Length(d), k = tracers[i].t / tracers[i].dur, head = len * k, tail = fmaxf(0, head - 1.4f);
            Vector3 mid = Vector3Add(tracers[i].a, Vector3Scale(nd, (head + tail) * 0.5f));
            if (len < 0.5f) continue;
            prim(PR_CUBE, basis_dir(mid, nd), 0, 0, 0, 0, 0, 0, 0.016f, 0.016f, fmaxf(0.1f, head - tail), rgb(255, 240, 170), 1.0f, 0);
        }

    for (i = 0; i < NPART; i++)                                  /* zarrachalar */
        if (parts[i].life > 0) {
            Part *p = &parts[i];
            float k = clampf(p->life / p->maxlife, 0, 1), sz = p->size * (p->grav < 0 ? (2.0f - k) : (0.6f + 0.4f * k));
            Color c = p->col;
            Matrix M = M_at(p->pos, p->life * 6.0f, 1.0f);
            c.a = (unsigned char)(255.0f * clampf(k * 1.6f, 0, 1));
            if (p->shape) prim(PR_CUBE, M, 0, 0, 0, 0, 0, 0, sz, sz * 0.35f, sz * 1.4f, c, p->em, 0);
            else prim(PR_SPHERE, M, 0, 0, 0, 0, 0, 0, sz, sz, sz, c, p->em, 0);
        }
}

/* ---- qurol modeli (birinchi shaxs) ---- */
static void limb(Matrix par, Vector3 a, Vector3 b, float r, Color c) {
    Vector3 y = Vector3Subtract(b, a), x, z;
    float len = Vector3Length(y);
    Matrix m = MatrixIdentity();
    y = Vector3Scale(y, 1.0f / len);
    x = Vector3Normalize(Vector3CrossProduct(y, fabsf(y.z) > 0.9f ? v3(1, 0, 0) : v3(0, 0, 1)));
    z = Vector3CrossProduct(x, y);
    m.m0 = x.x; m.m1 = x.y; m.m2 = x.z;
    m.m4 = y.x; m.m5 = y.y; m.m6 = y.z;
    m.m8 = z.x; m.m9 = z.y; m.m10 = z.z;
    m.m12 = a.x; m.m13 = a.y; m.m14 = a.z;
    prim(PR_CYL, MatrixMultiply(m, par), 0, 0, 0, 0, 0, 0, r, len, r, c, 0, 0);
}

static void muzzle_flash(Matrix M, float x, float y, float z) {
    float s = frange(0.8f, 1.2f);
    sphe(M, x, y, z + 0.05f, 0.035f * s, 0.035f * s, 0.11f * s, rgb(255, 214, 110), 1.0f);
    sphe(M, x, y, z + 0.02f, 0.06f * s, 0.06f * s, 0.05f * s, rgb(255, 250, 220), 1.0f);
    cubee(M, x, y, z + 0.05f, 0, 0, frange(0, 1.5f), 0.2f * s, 0.012f, 0.012f, rgb(255, 230, 140), 1.0f);
    cubee(M, x, y, z + 0.05f, 0, 0, frange(0, 1.5f) + 1.57f, 0.17f * s, 0.012f, 0.012f, rgb(255, 230, 140), 1.0f);
}

static void draw_gun(void) {
    static const Color SKIN = { 226, 174, 140, 255 }, SLEEVE = { 54, 74, 58, 255 };
    Color dark = rgb(46, 48, 54), mid = rgb(70, 72, 80), black = rgb(26, 26, 30), wood = rgb(120, 78, 46);
    float tm = (float)GetTime(), s, k;
    float hx = 0.20f, hy = -0.20f, hz = 0.46f;       /* hip */
    float ax = 0.0f, ay = -0.115f, az = 0.36f;       /* ADS */
    float px, py, pz, rx = 0, ry = -0.04f, rz = 0;
    float bobx = sinf(G.bobp) * 0.008f, boby = fabsf(cosf(G.bobp)) * 0.008f * fminf(1.0f, Vector3Length(pvel) / 3.0f);
    Matrix M;

    px = Lerp(hx, ax, G.ads); py = Lerp(hy, ay, G.ads); pz = Lerp(hz, az, G.ads);
    px += bobx * (1 - G.ads); py -= boby * (1 - G.ads);
    pz -= G.recoil * (G.cw == 1 ? 0.10f : 0.045f);
    rx -= G.recoil * (G.cw == 1 ? 0.16f : 0.07f);
    if (G.reload > 0) {
        k = 1.0f - G.reload / WEAPONS[G.cw].reload;
        s = sinf(k * PI_F);
        py -= 0.20f * s; rx += -0.55f * s; rz += 0.35f * s; px -= 0.05f * s;
    }
    if (G.sw > 0) {
        s = sinf((1.0f - G.sw / 0.4f) * PI_F);
        py -= 0.32f * s; rx += -0.7f * s;
    }
    if (G.dyn_anim > 0) py -= 0.3f;
    py += sinf(tm * 1.6f) * 0.0025f;
    M = M_at3(v3(px, py, pz), rx, ry, rz, 0.8f);

    if (G.dyn_anim > 0) {                                        /* dinamit tayoqchasi */
        float p = 1.0f - G.dyn_anim / 0.32f;
        Matrix D2 = M_at3(v3(0.2f - 0.2f * p, -0.16f + 0.14f * p, 0.38f + 0.45f * p), -0.5f * p, 0, 0.2f, 1.0f);
        cyl(D2, 0, -0.06f, 0, 0, 0, 0, 0.028f, 0.22f, rgb(200, 36, 34));
        cyl(D2, 0, 0.16f, 0, 0, 0, 0, 0.006f, 0.05f, rgb(60, 50, 40));
        sphe(D2, 0, 0.22f, 0, 0.022f, 0.022f, 0.022f, rgb(255, 210, 90), 1.0f);
        sph(D2, 0, -0.1f, 0, 0.055f, 0.06f, 0.05f, SKIN);
        limb(D2, v3(0.02f, -0.12f, 0), v3(0.2f, -0.45f, -0.3f), 0.045f, SKIN);
        limb(D2, v3(0.08f, -0.22f, -0.1f), v3(0.35f, -0.7f, -0.55f), 0.065f, SLEEVE);
    }

    if (G.cw == 0) {                                             /* PISTOLET */
        cube(M, 0, 0.045f, 0.12f, 0, 0, 0, 0.062f, 0.07f, 0.30f, dark);
        cube(M, 0, 0.085f, 0.12f, 0, 0, 0, 0.022f, 0.012f, 0.28f, mid);
        cyl(M, 0, 0.045f, 0.26f, 1.5708f, 0, 0, 0.014f, 0.07f, black);
        cube(M, 0, -0.008f, 0.08f, 0, 0, 0, 0.058f, 0.04f, 0.22f, mid);
        cube(M, 0, -0.038f, 0.1f, 0, 0, 0, 0.012f, 0.03f, 0.07f, black);
        cube(M, 0, -0.095f, -0.025f, -0.22f, 0, 0, 0.056f, 0.14f, 0.07f, black);
        cube(M, 0, 0.09f, 0.255f, 0, 0, 0, 0.01f, 0.016f, 0.012f, rgb(240, 240, 240));
        cube(M, 0, 0.09f, -0.02f, 0, 0, 0, 0.03f, 0.016f, 0.012f, rgb(30, 30, 30));
        sph(M, 0.012f, -0.1f, -0.035f, 0.05f, 0.07f, 0.055f, SKIN);
        sph(M, -0.03f, -0.03f, 0.04f, 0.022f, 0.022f, 0.05f, SKIN);
        limb(M, v3(0.02f, -0.11f, -0.06f), v3(0.28f, -0.34f, -0.5f), 0.045f, SKIN);
        limb(M, v3(0.15f, -0.24f, -0.28f), v3(0.45f, -0.56f, -0.85f), 0.065f, SLEEVE);
        if (G.flash > 0) muzzle_flash(M, 0, 0.045f, 0.31f);
    } else if (G.cw == 1) {                                      /* MILTIQ */
        cube(M, 0, 0, 0.05f, 0, 0, 0, 0.07f, 0.09f, 0.30f, mid);
        cyl(M, 0, 0.04f, 0.2f, 1.5708f, 0, 0, 0.024f, 0.62f, black);
        cyl(M, 0, -0.005f, 0.2f, 1.5708f, 0, 0, 0.02f, 0.52f, dark);
        cube(M, 0, -0.025f, 0.45f, 0, 0, 0, 0.066f, 0.05f, 0.2f, wood);
        cube(M, 0, -0.075f, -0.12f, -0.35f, 0, 0, 0.05f, 0.14f, 0.07f, wood);
        cube(M, 0, -0.03f, -0.33f, 0, 0, 0, 0.055f, 0.1f, 0.3f, wood);
        sphe(M, 0, 0.075f, 0.8f, 0.012f, 0.012f, 0.012f, rgb(255, 210, 90), 0.8f);
        sph(M, 0.01f, -0.1f, -0.11f, 0.05f, 0.07f, 0.055f, SKIN);
        sph(M, -0.01f, -0.065f, 0.45f, 0.055f, 0.045f, 0.1f, SKIN);
        limb(M, v3(0.02f, -0.11f, -0.13f), v3(0.28f, -0.35f, -0.55f), 0.045f, SKIN);
        limb(M, v3(0.15f, -0.24f, -0.33f), v3(0.45f, -0.56f, -0.9f), 0.065f, SLEEVE);
        limb(M, v3(-0.01f, -0.08f, 0.42f), v3(-0.18f, -0.3f, 0.0f), 0.04f, SKIN);
        limb(M, v3(-0.12f, -0.22f, 0.2f), v3(-0.35f, -0.5f, -0.35f), 0.058f, SLEEVE);
        if (G.flash > 0) muzzle_flash(M, 0, 0.04f, 0.84f);
    } else {                                                     /* AVTOMAT */
        cube(M, 0, 0.01f, 0.08f, 0, 0, 0, 0.066f, 0.095f, 0.40f, dark);
        cube(M, 0, 0.065f, 0.08f, 0, 0, 0, 0.03f, 0.012f, 0.36f, mid);
        cyl(M, 0, 0.02f, 0.27f, 1.5708f, 0, 0, 0.018f, 0.27f, black);
        cube(M, 0, -0.12f, 0.1f, 0.15f, 0, 0, 0.04f, 0.2f, 0.07f, black);
        cube(M, 0, -0.08f, -0.08f, -0.3f, 0, 0, 0.05f, 0.13f, 0.06f, black);
        cube(M, 0, -0.07f, 0.3f, 0, 0, 0, 0.04f, 0.08f, 0.05f, mid);
        cube(M, 0, 0.09f, 0.12f, 0, 0, 0, 0.04f, 0.04f, 0.06f, black);
        sphe(M, 0, 0.092f, 0.15f, 0.012f, 0.012f, 0.012f, rgb(255, 40, 40), 1.0f);
        cube(M, 0, 0.0f, -0.25f, 0, 0, 0, 0.04f, 0.07f, 0.2f, dark);
        sph(M, 0.012f, -0.09f, -0.09f, 0.05f, 0.07f, 0.055f, SKIN);
        sph(M, -0.01f, -0.06f, 0.3f, 0.05f, 0.05f, 0.06f, SKIN);
        limb(M, v3(0.02f, -0.1f, -0.1f), v3(0.28f, -0.34f, -0.52f), 0.045f, SKIN);
        limb(M, v3(0.15f, -0.24f, -0.3f), v3(0.45f, -0.56f, -0.88f), 0.065f, SLEEVE);
        limb(M, v3(-0.01f, -0.07f, 0.3f), v3(-0.2f, -0.3f, 0.0f), 0.04f, SKIN);
        limb(M, v3(-0.13f, -0.22f, 0.15f), v3(-0.36f, -0.5f, -0.35f), 0.058f, SLEEVE);
        if (G.flash > 0) muzzle_flash(M, 0, 0.02f, 0.56f);
    }
}

static RenderTexture2D vmrt;

static void render_viewmodel(void) {
    Camera3D vc;
    Vector3 vp = { 0, 0, 0 }, vl = Vector3Normalize(v3(0.45f, -0.7f, 0.55f));
    vc.position = vp; vc.target = v3(0, 0, 1); vc.up = v3(0, 1, 0); vc.fovy = 56.0f; vc.projection = CAMERA_PERSPECTIVE;
    SetShaderValue(lit, loc_view, &vp, SHADER_UNIFORM_VEC3);
    SetShaderValue(lit, loc_light, &vl, SHADER_UNIFORM_VEC3);
    set_fog(0.0f);
    cur_em = cur_ground = -1;
    BeginTextureMode(vmrt);
    ClearBackground(BLANK);
    BeginMode3D(vc);
    draw_gun();
    EndMode3D();
    EndTextureMode();
    {
        Vector3 sun = Vector3Negate(Vector3Normalize(SUN_DIR));
        SetShaderValue(lit, loc_light, &sun, SHADER_UNIFORM_VEC3);
    }
    set_fog(0.0072f);
}

/* ------------------------------------------------------------------ */
/* HUD (CS2 uslubida)                                                  */
/* ------------------------------------------------------------------ */
static void panel(float x, float y, float w, float h, Color c) {
    DrawRectangleRounded((Rectangle){ x, y, w, h }, 0.2f, 8, c);
}

static void radar_dot(Vector2 c, float R, Vector3 p, Color col, float r) {
    Vector3 f = fwd_vec(yaw, 0), rt = right_of(f), rel = Vector3Subtract(p, ppos);
    float range = 50.0f, sx = Vector3DotProduct(rel, rt) / range * R, sy = -Vector3DotProduct(rel, f) / range * R;
    float len = sqrtf(sx * sx + sy * sy);
    if (len > R * 0.92f) { sx *= R * 0.92f / len; sy *= R * 0.92f / len; col.a = (unsigned char)(col.a * 0.55f); }
    DrawCircleV((Vector2){ c.x + sx, c.y + sy }, r, col);
}

static void draw_radar(void) {
    Vector2 c = { 112, 112 };
    float R = 92;
    int i;
    DrawCircleV(c, R, rgba(8, 14, 10, 150));
    DrawCircleSector(c, R, -90 - 34, -90 + 34, 20, rgba(255, 255, 255, 22));
    DrawLine((int)(c.x - R), (int)c.y, (int)(c.x + R), (int)c.y, rgba(255, 255, 255, 26));
    DrawLine((int)c.x, (int)(c.y - R), (int)c.x, (int)(c.y + R), rgba(255, 255, 255, 26));
    DrawCircleLines((int)c.x, (int)c.y, R / 2, rgba(255, 255, 255, 26));
    DrawRing(c, R - 2.5f, R, 0, 360, 64, rgba(255, 255, 255, 110));
    for (i = 0; i < NBUSH; i++)
        if ((spots[i].state == ST_UP || spots[i].state == ST_RISE) && spots[i].rise > 0.4f) {
            int k = spots[i].kind;
            Color col = k == K_GOLD ? rgb(255, 215, 40) : k == K_FOX ? rgb(255, 130, 40) : rgb(245, 245, 245);
            radar_dot(c, R, spot_pos(&spots[i]), col, k == K_GOLD ? 4.5f : 3.2f);
        }
    for (i = 0; i < NFLY; i++) if (fl[i].active && !fl[i].hit) radar_dot(c, R, fl[i].pos, rgb(110, 200, 255), 3.0f);
    if (boar.active) radar_dot(c, R, v3(boar.x, 0, boar.z), ((int)(GetTime() * 6) & 1) ? rgb(255, 50, 40) : rgb(255, 150, 120), 6.0f);
    DrawTriangle((Vector2){ c.x, c.y - 8 }, (Vector2){ c.x - 5.5f, c.y + 6 }, (Vector2){ c.x + 5.5f, c.y + 6 }, rgb(255, 255, 255));
}

static void draw_hud(const Camera3D *cam, int best_s) {
    int i, mult = mult_now();
    float cx = SCR_W / 2.0f, cy = SCR_H / 2.0f, remaining = fmaxf(0, G.total - G.t);
    char buf[96];

    /* ekran chetlari: zarba va past HP */
    if (G.dmg_flash > 0) {
        float a = clampf(G.dmg_flash / 0.7f, 0, 1) * 0.7f;
        DrawRectangleGradientH(0, 0, 300, SCR_H, Fade(RED, a), BLANK);
        DrawRectangleGradientH(SCR_W - 300, 0, 300, SCR_H, BLANK, Fade(RED, a));
        DrawRectangleGradientV(0, 0, SCR_W, 220, Fade(RED, a), BLANK);
        DrawRectangleGradientV(0, SCR_H - 220, SCR_W, 220, BLANK, Fade(RED, a));
    }
    if (G.hp < 30) {
        float a = 0.15f + 0.12f * sinf((float)GetTime() * 5.0f);
        DrawRectangleGradientH(0, 0, 200, SCR_H, Fade(RED, a), BLANK);
        DrawRectangleGradientH(SCR_W - 200, 0, 200, SCR_H, BLANK, Fade(RED, a));
    }
    if (G.ads > 0.1f) {
        float a = G.ads * 0.55f;
        DrawRectangleGradientH(0, 0, 340, SCR_H, Fade(BLACK, a), BLANK);
        DrawRectangleGradientH(SCR_W - 340, 0, 340, SCR_H, BLANK, Fade(BLACK, a));
    }
    if (G.flash > 0) DrawCircleGradient((int)(SCR_W * 0.72f), (int)(SCR_H * 0.92f), 260, rgba(255, 200, 90, 70), BLANK);

    /* o'ldirilgan joyda ochko yozuvlari */
    for (i = 0; i < 10; i++)
        if (pops[i].life > 0) {
            Vector3 p = pops[i].pos;
            Vector2 sp;
            Vector3 f = Vector3Normalize(Vector3Subtract(cam->target, cam->position));
            p.y += (1.2f - pops[i].life) * 1.4f;
            if (Vector3DotProduct(Vector3Subtract(p, cam->position), f) < 0.2f) continue;
            sp = GetWorldToScreen(p, *cam);
            {
                Color c = pops[i].col;
                c.a = (unsigned char)(255 * clampf(pops[i].life * 2.2f, 0, 1));
                txt_c(pops[i].text, sp.x, sp.y - 14, 28, c);
            }
        }

    /* nishon */
    {
        float spread = G.bloom + (moving_fast() ? 0.8f : 0.0f) + (G.cw == 1 ? 3.0f : 0.0f);
        float gap = 5 + spread * 5.5f;
        Color cc = { 70, 255, 130, 235 };
        if (G.ads > 0.5f) gap *= 0.6f;
        if (G.cw == 1) DrawRing((Vector2){ cx, cy }, gap + 10, gap + 12, 0, 360, 48, Fade(cc, 0.8f));
        else {
            DrawRectangle((int)(cx - gap - 12), (int)(cy - 2), 12, 4, BLACK); DrawRectangle((int)(cx + gap), (int)(cy - 2), 12, 4, BLACK);
            DrawRectangle((int)(cx - 2), (int)(cy - gap - 12), 4, 12, BLACK); DrawRectangle((int)(cx - 2), (int)(cy + gap), 4, 12, BLACK);
            DrawRectangle((int)(cx - gap - 11), (int)(cy - 1), 10, 2, cc); DrawRectangle((int)(cx + gap + 1), (int)(cy - 1), 10, 2, cc);
            DrawRectangle((int)(cx - 1), (int)(cy - gap - 11), 2, 10, cc); DrawRectangle((int)(cx - 1), (int)(cy + gap + 1), 2, 10, cc);
        }
        DrawRectangle((int)(cx - 1), (int)(cy - 1), 2, 2, cc);
        if (G.hitmark > 0) {
            Color hc = G.hitmark_hs ? rgb(255, 60, 50) : rgb(255, 255, 255);
            float o = 7, l = 10;
            DrawLineEx((Vector2){ cx - o, cy - o }, (Vector2){ cx - o - l, cy - o - l }, 2.5f, hc);
            DrawLineEx((Vector2){ cx + o, cy - o }, (Vector2){ cx + o + l, cy - o - l }, 2.5f, hc);
            DrawLineEx((Vector2){ cx - o, cy + o }, (Vector2){ cx - o - l, cy + o + l }, 2.5f, hc);
            DrawLineEx((Vector2){ cx + o, cy + o }, (Vector2){ cx + o + l, cy + o + l }, 2.5f, hc);
        }
        if (G.reload > 0) {
            float k = 1.0f - G.reload / WEAPONS[G.cw].reload;
            DrawRectangle((int)(cx - 62), (int)(cy + 58), 124, 8, rgba(0, 0, 0, 160));
            DrawRectangle((int)(cx - 60), (int)(cy + 60), (int)(120 * k), 4, rgb(255, 220, 110));
        }
    }

    /* xabar va seriya */
    if (G.msg_t > 0 && G.msg[0]) {
        Color c = G.msg_col;
        c.a = (unsigned char)(255 * clampf(G.msg_t * 2.0f, 0, 1));
        txt_c(G.msg, cx, cy + 96, 34, c);
    }
    if (mult > 1) txt_c(fmt(TXT(S_COMBO), mult), cx, SCR_H - 150, 34, rgb(255, 215, 70));

    /* yuqori markaz: vaqt, ochko, rekord */
    panel(cx - 190, 10, 380, 66, rgba(0, 0, 0, 130));
    snprintf(buf, sizeof buf, "%d:%02d", (int)remaining / 60, (int)remaining % 60);
    txt_c(buf, cx, 14, 42, remaining < 10 ? rgb(255, 90, 70) : rgb(255, 255, 255));
    txt(TXT(S_SCORE), cx - 176, 16, 16, rgb(190, 200, 190));
    txt(fmt("%d", G.score), cx - 176, 34, 32, rgb(255, 255, 255));
    txt_r(TXT(S_BESTL), cx + 176, 16, 16, rgb(190, 200, 190));
    txt_r(fmt("%d", G.score > best_s ? G.score : best_s), cx + 176, 34, 32, rgb(255, 225, 120));

    draw_radar();

    /* vazifalar */
    panel(16, 218, 340, 34 + NMISSIONS * 30, rgba(0, 0, 0, 120));
    txt(TXT(S_MHEAD), 28, 222, 20, rgb(255, 230, 140));
    for (i = 0; i < NMISSIONS; i++) {
        int p = miss[i].progress > miss[i].target ? miss[i].target : miss[i].progress;
        float y = 252 + i * 30;
        Color c = miss[i].done ? rgb(120, 255, 140) : rgb(235, 235, 235);
        DrawRectangleLines(28, (int)y + 3, 18, 18, c);
        if (miss[i].done) DrawRectangle(32, (int)y + 7, 10, 10, c);
        txt(TXT(MISSION_LABEL[miss[i].type]), 56, y, 20, c);
        txt_r(fmt("%d / %d", p, miss[i].target), 340, y, 20, c);
    }

    /* o'ldirishlar yozuvi */
    for (i = 0; i < 4; i++)
        if (feed[i].life > 0) {
            float w = txt_w(feed[i].text, 20), a = clampf(feed[i].life * 1.5f, 0, 1);
            Color c = feed[i].col;
            c.a = (unsigned char)(255 * a);
            panel(SCR_W - 30 - w, 14 + i * 36, w + 24, 30, rgba(0, 0, 0, (int)(130 * a)));
            txt_r(feed[i].text, SCR_W - 18, 17 + i * 36, 20, c);
        }

    /* pastki chap: hayot */
    panel(20, SCR_H - 92, 270, 72, rgba(0, 0, 0, 140));
    {
        Color hc = G.hp > 60 ? rgb(120, 255, 140) : G.hp > 30 ? rgb(255, 220, 90) : rgb(255, 80, 70);
        DrawRectangle(36, SCR_H - 66, 8, 24, rgb(235, 60, 60)); DrawRectangle(28, SCR_H - 58, 24, 8, rgb(235, 60, 60));
        txt(fmt("%d", G.hp < 0 ? 0 : G.hp), 66, SCR_H - 86, 50, hc);
        DrawRectangle(150, SCR_H - 60, 124, 10, rgba(255, 255, 255, 40));
        DrawRectangle(150, SCR_H - 60, (int)(124 * clampf(G.hp / (float)MAX_HP, 0, 1)), 10, hc);
    }

    /* pastki o'ng: qurol va o'q */
    panel(SCR_W - 330, SCR_H - 112, 310, 92, rgba(0, 0, 0, 140));
    txt(TXT(S_W0 + G.cw), SCR_W - 316, SCR_H - 106, 22, rgb(150, 220, 255));
    {
        int ammo = G.ammo[G.cw];
        Color ac = ammo > WEAPONS[G.cw].mag / 4 ? rgb(255, 255, 255) : rgb(255, 90, 70);
        txt_r(G.reload > 0 ? "--" : fmt("%d", ammo), SCR_W - 150, SCR_H - 92, 58, ac);
        txt(fmt("/ %d", G.reserve[G.cw]), SCR_W - 140, SCR_H - 68, 30, rgb(190, 200, 200));
    }
    txt(fmt("%s x%d", TXT(S_DYN), G.dyn), SCR_W - 316, SCR_H - 42, 20, rgb(255, 150, 110));
    for (i = 0; i < 3; i++) {                                    /* qurol uyalari */
        Color c = i == G.cw ? rgb(255, 255, 255) : rgb(120, 130, 130);
        txt(fmt("%d", i + 1), SCR_W - 120 + i * 30, SCR_H - 44, 22, c);
    }

    /* to'ng'iz yo'nalishi */
    if (boar.active) {
        Vector3 f = fwd_vec(yaw, 0), rt = right_of(f), rel = v3(boar.x - ppos.x, 0, boar.z - ppos.z);
        float ang = atan2f(Vector3DotProduct(rel, rt), Vector3DotProduct(rel, f)), dist = Vector3Length(rel);
        int blink = ((int)(GetTime() * 5) & 1);
        Color c = blink ? rgb(255, 60, 50) : rgb(255, 160, 120);
        if (fabsf(ang) > 0.55f) {
            Vector2 dir = { sinf(ang), -cosf(ang) }, pos = { cx + dir.x * 330.0f, cy + dir.y * 230.0f }, perp = { -dir.y, dir.x };
            Vector2 tip = { pos.x + dir.x * 26, pos.y + dir.y * 26 }, b1 = { pos.x + perp.x * 18, pos.y + perp.y * 18 }, b2 = { pos.x - perp.x * 18, pos.y - perp.y * 18 };
            DrawTriangle(tip, b2, b1, c);
            DrawTriangle(tip, b1, b2, c);
            panel(pos.x - 34, pos.y + 24, 68, 28, rgba(0, 0, 0, 170)); txt_c(fmt("%d m", (int)dist), pos.x, pos.y + 26, 22, c);
        } else {
            Vector2 sp = GetWorldToScreen(v3(boar.x, 3.6f, boar.z), *cam);
            DrawTriangle((Vector2){ sp.x - 14, sp.y - 20 }, (Vector2){ sp.x, sp.y }, (Vector2){ sp.x + 14, sp.y - 20 }, c);
            txt_c(fmt("%d m", (int)dist), sp.x, sp.y - 46, 22, c);
        }
    }

}

/* ------------------------------------------------------------------ */
/* Ekranlar va menyular                                                */
/* ------------------------------------------------------------------ */
enum { SC_LANG, SC_DIFF, SC_BRIEF, SC_PLAY, SC_PAUSE, SC_END };
static int scene = SC_LANG;
static int running = 1;
static int best[3];
static int end_reason = 1, end_newrec = 0;
static const char *shot_file = NULL;
#ifdef SELFTEST
static char shot_buf[160];
static void set_shot(const char *n) { snprintf(shot_buf, sizeof shot_buf, "%s", n); shot_file = shot_buf; }
#endif

static void load_best(void) {
    FILE *f = fopen(SAVE_FILE, "rb");
    memset(best, 0, sizeof best);
    if (f) { if (fread(best, sizeof(int), 3, f) != 3) memset(best, 0, sizeof best); fclose(f); }
}
static void save_best(void) {
    FILE *f = fopen(SAVE_FILE, "wb");
    if (f) { fwrite(best, sizeof(int), 3, f); fclose(f); }
}

static void start_game(void) {
    int i;
    memset(&G, 0, sizeof G);
    G.total = G.base_total = (float)GAME_SECONDS;
    G.dyn = 2; G.hp = MAX_HP; G.fov = 72.0f; G.pending = 0;
    for (i = 0; i < 3; i++) { G.ammo[i] = WEAPONS[i].mag; G.reserve[i] = WEAPONS[i].reserve; }
    init_spots();
    memset(fl, 0, sizeof fl); memset(&boar, 0, sizeof boar); memset(&proj, 0, sizeof proj);
    memset(parts, 0, sizeof parts); memset(pops, 0, sizeof pops); memset(feed, 0, sizeof feed);
    for (i = 0; i < NTRACER; i++) { tracers[i].t = 1; tracers[i].dur = 0; }
    ppos = v3(0, 0, 0); pvel = v3(0, 0, 0); yaw = 0; pitch = 0;
    boar_timer = D->boar_gap * 0.7f + frange(0, 6);
    fly_timer = 2.0f;
    DisableCursor();
    ignore_mouse = 4;
    scene = SC_PLAY;
}

static void end_game(int reason) {
    EnableCursor();
    end_reason = reason;
    end_newrec = 0;
    if (G.score > best[diff_idx]) { best[diff_idx] = G.score; end_newrec = 1; save_best(); }
    scene = SC_END;
}

static int update_play(float dt, const Input *in) {
    update_player(dt, in);
    update_world(dt);
    G.t += dt;
    if (G.hp <= 0) return 2;
    if (G.t >= G.total) return 1;
    return 0;
}

static void begin_frame_world(const Camera3D *cam) {
    BeginMode3D(*cam);
    draw_world3d(cam);
    EndMode3D();
}

static void render_game(int overlay) {
    Camera3D cam = make_camera();
    render_viewmodel();
    BeginDrawing();
    ClearBackground(BLACK);
    begin_frame_world(&cam);
    DrawTextureRec(vmrt.texture, (Rectangle){ 0, 0, -(float)SCR_W, -(float)SCR_H }, (Vector2){ 0, 0 }, WHITE);
    draw_hud(&cam, best[diff_idx]);
    if (overlay) {
        DrawRectangle(0, 0, SCR_W, SCR_H, rgba(0, 0, 0, 150));
        txt_c(TXT(S_PAUSED), SCR_W / 2.0f, 250, 72, rgb(255, 255, 255));
        txt_c(TXT(S_RESUME), SCR_W / 2.0f, 350, 28, rgb(210, 230, 210));
        txt_c(TXT(S_ENDRUN), SCR_W / 2.0f, 392, 24, rgb(255, 170, 140));
    }
    if (shot_file) { rlDrawRenderBatchActive(); TakeScreenshot(shot_file); shot_file = NULL; }
    EndDrawing();
}

/* Menyular uchun orqa fon: sekin aylanayotgan o'rmon */
static void menu_background(void) {
    Camera3D cam;
    float a = (float)GetTime() * 0.10f;
    Vector3 p = v3(0, 1.8f, 0), f = fwd_vec(a, 0.03f);
    ppos = v3(0, 0, 0); yaw = a;
    G.fov = 66.0f; G.punch = 0; G.punch_yaw = 0; G.bobp = 0; G.shake = 0; G.ads = 0; G.cw = 0; G.flash = 0;
    cam.position = p; cam.target = Vector3Add(p, f); cam.up = v3(0, 1, 0); cam.fovy = 66.0f; cam.projection = CAMERA_PERSPECTIVE;
    BeginMode3D(cam);
    draw_world3d(&cam);
    EndMode3D();
    DrawRectangleGradientV(0, 0, SCR_W, SCR_H, rgba(0, 0, 0, 120), rgba(0, 0, 0, 190));
}

static int button(Rectangle r, const char *label, int enabled, int *hover_out) {
    Vector2 m = GetMousePosition();
    int hov = enabled && CheckCollisionPointRec(m, r);
    Color bg = !enabled ? rgba(60, 60, 60, 140) : hov ? rgba(90, 170, 90, 230) : rgba(20, 30, 22, 190);
    DrawRectangleRounded(r, 0.25f, 8, bg);
    DrawRectangleLinesEx(r, 2.0f, hov ? rgb(200, 255, 200) : rgba(255, 255, 255, 80));
    txt_c(label, r.x + r.width / 2, r.y + r.height / 2 - 14, 28, enabled ? rgb(255, 255, 255) : rgb(150, 150, 150));
    if (hover_out) *hover_out = hov;
    return hov && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static void scene_lang(void) {
    int i, pick = -1;
    BeginDrawing();
    ClearBackground(BLACK);
    menu_background();
    txt_c("TOVUQ OVI 3D", SCR_W / 2.0f, 110, 78, rgb(255, 225, 120));
    txt_c("Language   Til   Язык   Dil", SCR_W / 2.0f, 214, 26, rgb(220, 230, 220));
    for (i = 0; i < LANG_COUNT; i++) {
        Rectangle r = { SCR_W / 2.0f - 200, 270 + i * 84.0f, 400, 66 };
        int ok = i < 2 || font_ok;
        const char *label = lang_names[i];
        if (!ok) label = fmt("%s %s", i == 2 ? "Russian" : "Turkish", TXT(S_FONTMISSING));
        if (button(r, label, ok, NULL)) pick = i;
        if (ok && IsKeyPressed(KEY_ONE + i)) pick = i;
    }
    if (shot_file) { rlDrawRenderBatchActive(); TakeScreenshot(shot_file); shot_file = NULL; }
    EndDrawing();
    if (pick >= 0) { cur = pick; scene = SC_DIFF; }
}

static void scene_diff(void) {
    int i, pick = -1;
    static const int NAMES[3] = { S_EASY, S_NORMAL, S_HARD };
    BeginDrawing();
    ClearBackground(BLACK);
    menu_background();
    txt_c(TXT(S_TITLE), SCR_W / 2.0f, 110, 78, rgb(255, 225, 120));
    txt_c(TXT(S_SUB), SCR_W / 2.0f, 200, 28, rgb(220, 230, 220));
    txt_c(TXT(S_DIFF), SCR_W / 2.0f, 262, 30, rgb(255, 255, 255));
    for (i = 0; i < 3; i++) {
        Rectangle r = { SCR_W / 2.0f - 200, 320 + i * 84.0f, 400, 66 };
        if (button(r, fmt("%d   %s", i + 1, TXT(NAMES[i])), 1, NULL)) pick = i;
        if (IsKeyPressed(KEY_ONE + i)) pick = i;
    }
    if (shot_file) { rlDrawRenderBatchActive(); TakeScreenshot(shot_file); shot_file = NULL; }
    EndDrawing();
    if (pick >= 0) { diff_idx = pick; D = &DIFFS[pick]; gen_missions(pick); scene = SC_BRIEF; }
}

static void scene_brief(void) {
    int i, go = 0;
    float y;
    Color white = rgb(240, 244, 240), gold = rgb(255, 225, 120);
    BeginDrawing();
    ClearBackground(BLACK);
    menu_background();
    panel(40, 20, SCR_W - 80, SCR_H - 40, rgba(8, 14, 10, 170));
    txt_c(TXT(S_TITLE), SCR_W / 2.0f, 30, 52, gold);

    y = 100;
    y += txt_wrap(fmt(TXT(S_STORY), GAME_SECONDS), 72, y, 560, 20, white) + 14;
    txt(TXT(S_TARGETS), 72, y, 26, gold); y += 36;
    for (i = 0; i < K_COUNT; i++) {
        float x = 72 + (i % 2) * 290, yy = y + (i / 2) * 27;
        int pts = KI[i].points;
        Color c = i == K_FOX ? rgb(255, 160, 80) : i == K_GOLD ? rgb(255, 225, 90) : i == K_BOAR ? rgb(255, 110, 100) : white;
        txt(fmt("%s", TXT(S_A0 + i)), x, yy, 20, c);
        txt_r(i == K_FOX ? fmt("%d (%s)", pts, TXT(S_DONT)) : fmt("+%d", pts), x + 270, yy, 20, c);
    }
    y += 4 * 27 + 12;
    txt_wrap(TXT(S_THREAT), 72, y, 560, 19, rgb(255, 130, 110));

    txt(TXT(S_CTRLH), 690, 100, 26, gold);
    {
        float yc = 140;
        for (i = 0; i < 6; i++) yc += txt_wrap(TXT(S_CTRL0 + i), 690, yc, 540, 19, white) + 5;
        yc += 14;
        for (i = 0; i < 3; i++) yc += txt_wrap(TXT(S_WI0 + i), 690, yc, 540, 19, rgb(160, 225, 255)) + 5;
    }

    txt(fmt(TXT(S_BRIEF), MISSION_BONUS_PTS, MISSION_BONUS_SEC), 72, 470, 22, gold);
    for (i = 0; i < NMISSIONS; i++) {
        DrawRectangleLines(76, 508 + i * 32, 20, 20, white);
        txt(fmt("%s: %d", TXT(MISSION_LABEL[miss[i].type]), miss[i].target), 108, 506 + i * 32, 22, white);
    }
    {
        float a = 0.6f + 0.4f * sinf((float)GetTime() * 4.0f);
        txt_c(TXT(S_PRESS), SCR_W / 2.0f, 636, 28, rgba(255, 255, 255, (int)(255 * a)));
    }
    if (shot_file) { rlDrawRenderBatchActive(); TakeScreenshot(shot_file); shot_file = NULL; }
    EndDrawing();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) go = 1;
#ifdef SELFTEST
    go = 1;
#endif
    if (go) start_game();
}

static void scene_end(void) {
    int i, again = 0, rank;
    float cx = SCR_W / 2.0f, y = 190;
    BeginDrawing();
    ClearBackground(BLACK);
    menu_background();
    panel(cx - 360, 70, 720, 540, rgba(8, 14, 10, 190));
    txt_c(end_reason == 1 ? TXT(S_TIMEUP) : end_reason == 2 ? TXT(S_DIED) : TXT(S_QUIT), cx, 100, 58, end_reason == 2 ? rgb(255, 100, 90) : rgb(255, 225, 120));
    txt_c(fmt(TXT(S_FINAL), G.score), cx, y, 40, rgb(255, 255, 255)); y += 62;
    txt_c(fmt(TXT(S_HITS), G.hits), cx, y, 26, rgb(230, 240, 230)); y += 38;
    txt_c(fmt(TXT(S_ACC), G.shots ? G.shots_hit * 100 / G.shots : 0), cx, y, 26, rgb(230, 240, 230)); y += 38;
    txt_c(fmt(TXT(S_MSUM), G.missions_done), cx, y, 26, rgb(230, 240, 230)); y += 38;
    rank = G.score < 250 ? S_RANK0 : G.score < 600 ? S_RANK1 : G.score < 1200 ? S_RANK2 : S_RANK3;
    txt_c(TXT(rank), cx, y, 30, rgb(150, 220, 255)); y += 52;
    if (end_newrec && ((int)(GetTime() * 3) & 1)) txt_c(TXT(S_NEWREC), cx, y, 34, rgb(120, 255, 140));
    y += 48;
    txt_c(fmt(TXT(S_BEST), best[diff_idx]), cx, y, 28, rgb(255, 225, 120));
    txt_c(TXT(S_AGAIN), cx, 548, 22, rgb(220, 230, 220));
    for (i = 0; i < 1; i++) {}
    if (shot_file) { rlDrawRenderBatchActive(); TakeScreenshot(shot_file); shot_file = NULL; }
    EndDrawing();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_ENTER)) again = 1;
    if (IsKeyPressed(KEY_ESCAPE)) running = 0;
    if (again) scene = SC_DIFF;
}

/* ------------------------------------------------------------------ */
/* Sinov rejimi (faqat -DSELFTEST bilan): bot o'zi o'ynaydi            */
/* ------------------------------------------------------------------ */
#ifdef SELFTEST
static float wrap_pi(float a) { while (a > PI_F) a -= 2 * PI_F; while (a < -PI_F) a += 2 * PI_F; return a; }
static int bot_nofire = 0, bot_boarfront = 0, bot_dyn = 0;
static Input bot_input(float dt) {
    Input in;
    Vector3 e = eye(), fcur = fwd_vec(yaw, pitch), bdir = { 0, 0, 1 };
    float bang = 9.0f, sens = 0.0021f * (G.fov / 72.0f);
    int tt, i, n, have = 0, sel;
    memset(&in, 0, sizeof in);
    for (tt = 0; tt < 3; tt++) {
        n = tt == 0 ? NBUSH : (tt == 1 ? NFLY : 1);
        for (i = 0; i < n; i++) {
            Vector3 bc, hc, d;
            float br, hr, ang;
            int hs_ok;
            if (!tgt_geom(tt, i, &bc, &br, &hc, &hr, &hs_ok)) continue;
            if (tt == 0 && spots[i].kind == K_FOX) continue;
            d = Vector3Normalize(Vector3Subtract(hs_ok ? hc : bc, e));
            ang = acosf(clampf(Vector3DotProduct(d, fcur), -1, 1));
            if (tt == 2) ang -= 0.8f;
            if (ang < bang) { bang = ang; bdir = d; have = 1; }
        }
    }
    if (have) {
        float eyaw = wrap_pi(atan2f(bdir.x, bdir.z) - (yaw + G.punch_yaw)), ep = asinf(bdir.y) - (pitch + G.punch);
        float step = 8.0f * dt;
        in.dx = -clampf(eyaw, -step, step) / sens;
        in.dy = -clampf(ep, -step, step) / sens;
        if (fabsf(eyaw) < 0.02f && fabsf(ep) < 0.02f) { in.fire_pressed = 1; in.fire_down = 1; }
    }
    if (bot_nofire) { in.fire_pressed = in.fire_down = 0; }
    if (G.ammo[G.cw] <= 0) in.reload = 1;
    sel = ((int)(G.t / 8.0f)) % 3;
    if (sel != G.cw && G.sw <= 0) in.sw[sel] = 1;
    if (!bot_nofire && boar.active && G.dyn > 0 && Vector3Distance(v3(boar.x, 0, boar.z), ppos) < 16.0f) in.dyn = 1;
    in.ads = fmodf(G.t, 7.0f) < 3.0f;
    in.mz = sinf(G.t * 0.6f); in.mx = 0.6f * cosf(G.t * 0.45f);
    return in;
}
#endif

/* ------------------------------------------------------------------ */
/* Asosiy dastur                                                       */
/* ------------------------------------------------------------------ */
int main(int argc, char **argv) {
    float test_seconds = 0, shots_at[8];
    int nshots = 0, shot_idx = 0, menus_shots = 0;
    (void)argc; (void)argv; (void)test_seconds; (void)shots_at; (void)nshots; (void)shot_idx; (void)menus_shots;

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(SCR_W, SCR_H, "Tovuq Ovi 3D");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
    rlSetClipPlanes(0.08, 1200.0);
    load_font();
    init_audio();
    init_gfx();
    gen_world();
    SetRandomSeed((unsigned)time(NULL));
    vmrt = LoadRenderTexture(SCR_W, SCR_H);
    load_best();
    init_spots();
    G.fov = 72.0f;

#ifdef SELFTEST
    {
        int a;
        for (a = 1; a < argc; a++) {
            if (!strcmp(argv[a], "--lang") && a + 1 < argc) cur = atoi(argv[++a]);
            else if (!strcmp(argv[a], "--diff") && a + 1 < argc) { diff_idx = atoi(argv[++a]); D = &DIFFS[diff_idx]; }
            else if (!strcmp(argv[a], "--seconds") && a + 1 < argc) test_seconds = (float)atof(argv[++a]);
            else if (!strcmp(argv[a], "--menus")) menus_shots = 1;
            else if (!strcmp(argv[a], "--aimonly")) bot_nofire = 1;
            else if (!strcmp(argv[a], "--boarfront")) bot_boarfront = 1;
            else if (!strcmp(argv[a], "--dyn")) bot_dyn = 1;
            else if (!strcmp(argv[a], "--shot") && a + 1 < argc && nshots < 8) shots_at[nshots++] = (float)atof(argv[++a]);
        }
        SetRandomSeed(7);
        if (menus_shots) {
            /* menyular: har bir ekran uchun bitta rasm */
            int k;
            for (k = 0; k < 4; k++) {
                set_shot(fmt("menu_lang_%d.png", cur));
                scene_lang(); scene_lang();
            }
            scene = SC_DIFF; set_shot(fmt("menu_diff_%d.png", cur)); scene_diff(); scene_diff();
            gen_missions(diff_idx); scene = SC_BRIEF; set_shot(fmt("menu_brief_%d.png", cur)); scene_brief();
            CloseWindow();
            return 0;
        }
        gen_missions(diff_idx);
        start_game();
        while (running && scene == SC_PLAY) {
            Input in = bot_input(1.0f / 30.0f);
            int r;
            if (bot_boarfront && !boar.active && G.t > 0.4f && G.t < 0.7f) {
                boar.active = 1; boar.hp = D->boar_hp; boar.zig = 0;
                boar.x = ppos.x + sinf(yaw) * 15.0f; boar.z = ppos.z + cosf(yaw) * 15.0f;
            }
            if (bot_dyn && G.t > 1.0f && G.t < 1.1f) in.dyn = 1;
            r = update_play(1.0f / 30.0f, &in);
            if (shot_idx < nshots && G.t >= shots_at[shot_idx]) { set_shot(fmt("shot_%d_%d.png", cur, shot_idx)); shot_idx++; }
            render_game(0);
            if (test_seconds > 0 && G.t >= test_seconds) r = 1;
            if (r) end_game(r);
        }
        printf("SELFTEST lang=%d diff=%d t=%.1f score=%d hits=%d shots=%d shots_hit=%d headshots=%d missions=%d hp=%d reason=%d\n",
               cur, diff_idx, G.t, G.score, G.hits, G.shots, G.shots_hit, G.headshots, G.missions_done, G.hp, end_reason);
        set_shot(fmt("end_%d.png", cur));
        scene_end(); scene_end();
        CloseWindow();
        return 0;
    }
#endif

    while (!WindowShouldClose() && running) {
        float dt = fminf(GetFrameTime(), 0.05f);
        switch (scene) {
            case SC_LANG:  scene_lang(); break;
            case SC_DIFF:  scene_diff(); break;
            case SC_BRIEF: scene_brief(); break;
            case SC_PLAY: {
                Input in = read_input();
                int r;
                if (IsKeyPressed(KEY_ESCAPE) || !IsWindowFocused()) { EnableCursor(); scene = SC_PAUSE; render_game(1); break; }
                r = update_play(dt, &in);
                render_game(0);
                if (r) end_game(r);
                break;
            }
            case SC_PAUSE:
                render_game(1);
                if (IsKeyPressed(KEY_Q)) end_game(0);
                else if ((IsKeyPressed(KEY_ESCAPE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) && IsWindowFocused()) { DisableCursor(); ignore_mouse = 4; scene = SC_PLAY; }
                break;
            case SC_END: scene_end(); break;
        }
    }

    UnloadRenderTexture(vmrt);
    if (audio_ok) CloseAudioDevice();
    CloseWindow();
    return 0;
}
