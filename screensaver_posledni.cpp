#include <cmath>
#include <iostream>
#include <raylib.h>
#include <vector>
#include <string>
using namespace std;
const int height = 800;
const int width = 1600;
int pocet_slepic = 4;


Sound krupnuti_vejce;
Sound metal_pipe;
Sound kamen;
class stone {
    public:
        Vector2 position;
        Texture2D texture;
        stone(Vector2 inposition, Texture2D itexture){
            position = inposition;
            texture = itexture;
        }
        void update();
        void draw(){
            DrawTextureEx(texture, {position.x -100, position.y-100},0,0.4,Fade(WHITE, 1));
        }
};


class vzkaz {
    public:
        string text;
        Vector2 position;
        Color color;
        float casovac = 0;
        float how_long;
        vzkaz(string t, Vector2 pos, Color c, float hl){
            text = t;
            position = pos;
            color = c;
            how_long = hl;
        }
        void draw(float dt){
            casovac += dt;
            if (casovac < 2){
                DrawText(text.c_str(), position.x, position.y, 20, color);
            }
        }
};
class image{
    public:
        float rotation = 45;
        float pruhlednost = 1;
        float scale;
        bool dulezite = true;
        Vector2 velocity;
        Vector2 position;
        Texture2D texture;
        float casovac = 0;
        image(float iscale,Texture2D ibarva, float inx, float iny, Vector2 v, float ir){
            position.x = inx;
            position.y = iny;
            velocity = v;
            texture = ibarva;
            rotation = ir;
            scale = iscale;
        };
        void draw(){
            DrawTextureEx(texture, {position.x - (scale*89)/2, position.y-(scale*89)/2},rotation,scale,Fade(WHITE, pruhlednost));
        }
};
float Distance(Vector2 a, Vector2 b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}
vector <Texture2D> textury;
vector <float> scales = {0.5f, 0.2f, 0.2f, 0.3f};
Texture2D blood_texture;
Texture2D egg_texture;
Texture2D sutr_texture;
void LoadTextures() {
    textury.push_back(LoadTexture("hen.png"));
    textury.push_back(LoadTexture("bear.png"));
    textury.push_back(LoadTexture("duck.png"));
    textury.push_back(LoadTexture("deer.png"));
    sutr_texture= LoadTexture("boulder.png");
    egg_texture = LoadTexture("egg.png");
    blood_texture = LoadTexture("blood.png");
    krupnuti_vejce = LoadSound("egg.mp3");
    metal_pipe = LoadSound("metal_pipe.mp3");
    kamen = LoadSound("boulder.mp3");
}
vector <int> potreba_nohou = {2, 4, 2, 4}; // Počet nohou pro každé zvíře
vector <Color> barvy = {WHITE, BLACK, BLUE, GREEN};
int current_index_barev_modu = 0;
Color barva_pozadi = WHITE;
vector <string> random_vzkazy = {"Jsem unaveny", "Kam to jdu?", "Mam hlad"};
void update() {
    if (IsKeyPressed(KEY_UP)){
        if (current_index_barev_modu < barvy.size()-1) current_index_barev_modu++; else current_index_barev_modu = 0;
    }
    if (IsKeyPressed(KEY_DOWN)){
        if (current_index_barev_modu > 0) current_index_barev_modu--; else current_index_barev_modu = barvy.size()-1;
    }
    barva_pozadi = barvy[current_index_barev_modu];
}



class cela_slepice {
    public:
        vector <image> slepice;
        vzkaz vzkazz = vzkaz("", {0, 0}, WHITE, 0);
        float cas_spat = rand() % 10 + 5;
        float casovac_vzkazu = 100;
        Vector2 pozice_slepice = {width/2, height/2};
        Vector2 rychlosti_slepice = {20, 20};
        bool prava_noha = false;
        float rotace = 45;
        bool sleep = false;
        float random_vzkazy_casovac = 5;
        float casovac_zmeny = 1;
        cela_slepice(Vector2 pos, Vector2 invel, float inrot) {
            pozice_slepice = pos;
            rychlosti_slepice = invel;
            rotace = inrot;
        }
};
Vector2 prvni_slepice;
vector <cela_slepice> cele_slepice;
int zabitych_slepic = 0;
int indexx = 0;

void stone::update() {
    for (int o = 0; o < cele_slepice.size(); o++){
        if (Distance(cele_slepice[o].pozice_slepice, position) < 100){
            zabitych_slepic++;
            PlaySound(metal_pipe);
            cele_slepice[o].slepice.push_back(image(0.1, blood_texture, cele_slepice[o].pozice_slepice.x - 100, cele_slepice[o].pozice_slepice.y - 100, {0,0}, 0));          
            float rand_x = rand() % (width - 200) + 100;
            float rand_y = rand() % (height - 200) + 100;
            cele_slepice[o].pozice_slepice = {rand_x, rand_y};
            float rand_v_x = rand() % 30 + 20;
            float rand_v_y = rand() % 30 + 20;
            cele_slepice[o].rychlosti_slepice = {rand_v_x, rand_v_y};
            cele_slepice[o].rotace = rand()%360;
            cele_slepice[o].sleep = true, cele_slepice[o].cas_spat = 2;
        }
    }
}

vector <stone> sutry;
int main(){
    update();
    InitWindow(width, height, "screensaver ASMR");
    for (int p = 0; p < pocet_slepic; p++){
        float rand_x = rand() % (width - 200) + 100;
        float rand_y = rand() % (height - 200) + 100;
        prvni_slepice = {rand_x, rand_y};
        float rand_v_x = rand() % 30 + 20;
        float rand_v_y = rand() % 30 + 20;
        cele_slepice.push_back(cela_slepice(prvni_slepice, {rand_v_x, rand_v_y}, rand()%360));
    }
    InitAudioDevice();
    LoadTextures();
    while(!WindowShouldClose()){
        float scale = scales[current_index_barev_modu];
        float dt = GetFrameTime();
        BeginDrawing();
        update();
        for (int s = 0; s<sutry.size(); s++){
            sutry[s].update();
            sutry[s].draw();
        }
        ClearBackground(barva_pozadi);
        for (int j = 0; j < cele_slepice.size(); j++){
            Vector2 porovnavam =cele_slepice[j].pozice_slepice;
            for (int h=0; h < j; h++){ 
                if (Distance(cele_slepice[h].pozice_slepice, porovnavam) < 50){
                    cele_slepice[h].sleep = true, cele_slepice[h].cas_spat = 2;
                    cele_slepice[j].sleep = true, cele_slepice[j].cas_spat = 2;
                    cele_slepice[j].slepice.push_back(image(0.1, blood_texture, cele_slepice[j].pozice_slepice.x-100, cele_slepice[j].pozice_slepice.y-100, {0,0}, 0));
                    zabitych_slepic++;
                    PlaySound(metal_pipe);
                    float rand_x = rand() % (width - 200) + 100;
                    float rand_y = rand() % (height - 200) + 100;
                    prvni_slepice = {rand_x, rand_y};
                    float rand_v_x = rand() % 30 + 20;
                    float rand_v_y = rand() % 30 + 20;
                    cele_slepice [h].pozice_slepice = {rand_x, rand_y};
                    cele_slepice [h].rychlosti_slepice = {rand_v_x, rand_v_y};
                    cele_slepice [h].rotace = rand()%360;
                }
            }

            cele_slepice[j].casovac_zmeny += dt, cele_slepice[j].casovac_vzkazu += dt, cele_slepice[j].random_vzkazy_casovac -= dt;
    
            for (int i = 0; i < cele_slepice[j].slepice.size(); i++){
                cele_slepice[j].slepice[i].draw();
                if (cele_slepice[j].slepice.size() - i > potreba_nohou[current_index_barev_modu]) cele_slepice[j].slepice[i].dulezite = false; // pokud je víc nohou než potřeba, tak se noha stane nedůležitou
                if (!cele_slepice[j].sleep || !cele_slepice[j].slepice[i].dulezite) cele_slepice[j].slepice[i].casovac += dt;
                if (cele_slepice[j].slepice[i].casovac > 0.5){
                    cele_slepice[j].slepice[i].casovac = 0;
                    cele_slepice[j].slepice[i].pruhlednost -= 0.2;
                    if (cele_slepice[j].slepice[i].pruhlednost <=0) cele_slepice[j].slepice.erase(cele_slepice[j].slepice.begin() + i), i--;
                }
            }
            cele_slepice[j].vzkazz.draw(dt);
            if (cele_slepice[j].vzkazz.casovac > cele_slepice[j].vzkazz.how_long) cele_slepice[j].vzkazz = vzkaz("", {0, 0}, WHITE, 0);
            if (Distance(cele_slepice[j].pozice_slepice, GetMousePosition()) < 100){
                cele_slepice[j].rychlosti_slepice.x = (cele_slepice[j].pozice_slepice.x - GetMousePosition().x) * 1;
                cele_slepice[j].rychlosti_slepice.y = (GetMousePosition().y-cele_slepice[j].pozice_slepice.y) * 1;
                float howlong = 2;
                if (cele_slepice[j].casovac_vzkazu > howlong){
                    cele_slepice[j].casovac_vzkazu= 0;
                    if (!cele_slepice[j].sleep) cele_slepice[j].vzkazz = vzkaz("utek", {cele_slepice[j].pozice_slepice.x - 100, cele_slepice[j].pozice_slepice.y - 50}, RED, howlong);
                    else{
                        cele_slepice[j].vzkazz = (vzkaz("Probudil si me!", {cele_slepice[j].pozice_slepice.x - 100, cele_slepice[j].pozice_slepice.y - 50}, RED, 1));
                        cele_slepice[j].sleep = false, cele_slepice[j].cas_spat = rand() % 13 + 10;
                    }
                }
            }
            cele_slepice[j].cas_spat -= dt;
            if (!cele_slepice[j].sleep){
                if (cele_slepice[j].cas_spat <= 0){
                    cele_slepice[j].sleep = true;
                    float random_x = rand()%(width-60)+30;
                    float random_y = rand()%(height-60)+30;
                    sutry.push_back(stone({random_x, random_y}, sutr_texture));
                    PlaySound(kamen);
                    cele_slepice[j].cas_spat = rand() % 10 + 5;
                    cele_slepice[j].vzkazz = (vzkaz("zZZzZ", {cele_slepice[j].pozice_slepice.x - 100, cele_slepice[j].pozice_slepice.y - 50}, BLUE, cele_slepice[j].cas_spat));
                }
                if (cele_slepice[j].random_vzkazy_casovac <=0){
                    cele_slepice[j].vzkazz = vzkaz(random_vzkazy[indexx], {cele_slepice[j].pozice_slepice.x - 100, cele_slepice[j].pozice_slepice.y - 50}, ORANGE, 2);
                    cele_slepice[j].random_vzkazy_casovac = rand() % 20 + 20;
                    if (rand()%2 == 0 || current_index_barev_modu != 0){
                        int indexx = rand() % random_vzkazy.size();
                        cele_slepice[j].vzkazz = vzkaz(random_vzkazy[indexx], {cele_slepice[j].pozice_slepice.x - 100, cele_slepice[j].pozice_slepice.y - 50}, ORANGE, 2);
                    }else cele_slepice[j].slepice.push_back(image(0.1, egg_texture, cele_slepice[j].pozice_slepice.x, cele_slepice[j].pozice_slepice.y, {0, 0}, 0)), PlaySound(krupnuti_vejce);
                }
                if(cele_slepice[j].casovac_zmeny > 0.5){
                    bool rand_slepice_y = true;
                    bool rand_slepice_x = true;
                    const int rychlost_otoceni = 170;
                    if (cele_slepice[j].pozice_slepice.x > width-rychlost_otoceni){
                        cele_slepice[j].rychlosti_slepice.x -= rychlost_otoceni-width+cele_slepice[j].pozice_slepice.x;
                        rand_slepice_x = false;
                    }
                    if (cele_slepice[j].pozice_slepice.x < rychlost_otoceni){
                        cele_slepice[j].rychlosti_slepice.x +=rychlost_otoceni-cele_slepice[j].pozice_slepice.x;
                        rand_slepice_x = false;
                    }
                    if (cele_slepice[j].pozice_slepice.y > height-rychlost_otoceni){
                        cele_slepice[j].rychlosti_slepice.y += rychlost_otoceni-height+cele_slepice[j].pozice_slepice.y;
                        rand_slepice_y = false;
                    }
                    if (cele_slepice[j].pozice_slepice.y < rychlost_otoceni){
                        cele_slepice[j].rychlosti_slepice.y -= rychlost_otoceni-cele_slepice[j].pozice_slepice.y;
                        rand_slepice_y = false;
                    }
                    if (rand_slepice_x && cele_slepice[j].rychlosti_slepice.x < 150) cele_slepice[j].rychlosti_slepice.x += (rand() % 50) / 5.0f;
                    if (rand_slepice_y && cele_slepice[j].rychlosti_slepice.y < 150) cele_slepice[j].rychlosti_slepice.y += (rand() % 50) / 5.0f;
                    if (rand_slepice_x && cele_slepice[j].rychlosti_slepice.x >100) cele_slepice[j].rychlosti_slepice.x -= (rand() % 50) / 5.0f;
                    if (rand_slepice_y && cele_slepice[j].rychlosti_slepice.y >100) cele_slepice[j].rychlosti_slepice.y -= (rand() % 50) / 5.0f;
                    float tangens = abs(cele_slepice[j].rychlosti_slepice.x/cele_slepice[j].rychlosti_slepice.y);
                    if (cele_slepice[j].rychlosti_slepice.x > 0 && cele_slepice[j].rychlosti_slepice.y > 0){
                        cele_slepice[j].rotace = atan(tangens)* 180.0 / 3.14159265358979323846;
                    } else if (cele_slepice[j].rychlosti_slepice.x < 0 && cele_slepice[j].rychlosti_slepice.y > 0){ 
                        cele_slepice[j].rotace = 360-(atan(tangens)* 180.0 / 3.14159265358979323846);
                    } else if (cele_slepice[j].rychlosti_slepice.x > 0 && cele_slepice[j].rychlosti_slepice.y < 0){
                        cele_slepice[j].rotace = 180-(atan(tangens)* 180.0 / 3.14159265358979323846);
                    } else if (cele_slepice[j].rychlosti_slepice.x < 0 && cele_slepice[j].rychlosti_slepice.y < 0){
                        cele_slepice[j].rotace = 180 + atan(tangens)* 180.0 / 3.14159265358979323846;
                    }
                    float rotace_ = cele_slepice[j].rotace;
                    if (cele_slepice[j].prava_noha){
                        rotace_ = cele_slepice[j].rotace + 7;    
                        float radians = cele_slepice[j].rotace * PI / 180.0f;
                        float offset = 50.0f;
                        float offset_x = sin(radians) * offset;
                        float offset_y = cos(radians) * offset;
                        cele_slepice[j].pozice_slepice.x += offset_x;
                        cele_slepice[j].pozice_slepice.y += offset_y;
                        rotace_ = cele_slepice[j].rotace + 20;
                    } else rotace_ = cele_slepice[j].rotace - 20;
                    cele_slepice[j].prava_noha = !cele_slepice[j].prava_noha;
                    cele_slepice[j].pozice_slepice.x += cele_slepice[j].rychlosti_slepice.x * 1;
                    cele_slepice[j].pozice_slepice.y -= cele_slepice[j].rychlosti_slepice.y * 1;
                    cele_slepice[j].slepice.push_back(image(scale, textury[current_index_barev_modu],cele_slepice[j].pozice_slepice.x, cele_slepice[j].pozice_slepice.y, cele_slepice[j].rychlosti_slepice, rotace_));
                    cele_slepice[j].casovac_zmeny = 0;
                }
            } else if (cele_slepice[j].cas_spat <= 0) cele_slepice[j].sleep = false, cele_slepice[j].cas_spat = rand() % 13 + 10;
        }
        Color barva_textu = BLACK;
        if (current_index_barev_modu == 1) barva_textu = WHITE;
        DrawText(("Zabito zvirat: " + to_string(zabitych_slepic)).c_str(), 10, 10, 20, barva_textu);
        EndDrawing();
    }
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
