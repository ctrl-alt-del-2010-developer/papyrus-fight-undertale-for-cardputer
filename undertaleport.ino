#include <M5Cardputer.h>

// --- GÖRSEL DOSYALARI ---
#include "fight.h"
#include "act.h"
#include "item.h"
#include "mercy.h"
#include "selectfight.h"
#include "selectact.h"
#include "selectitem.h"
#include "selecmercy.h"
#include "heart.h"
#include "enemy.h"
#include "bone.h"
#include "mrpenis.h"

// --- OYUN DEĞİŞKENLERİ ---
int playerHP = 20;      
int maxPlayerHP = 20;
bool hasSpaghetti = true; 
int enemyHP = 100;

enum GameState { MENU, DIALOG, DEFENSE, SPARED, WON };
GameState currentState = MENU;

// --- KOORDİNATLAR (GÜNCEL) ---
const int bY = 95;      // Butonlar
const int hpY = 88;     // Can barı (Bir tık aşağı çekildi)
const int boxY = 42;    // Savaş kutusu
const int boxX = 70;
const int boxW = 100;
const int boxH = 38;

int selectedBtn = 0; 
unsigned long stateTimer = 0;
String currentText = "";

float pX = boxX + 45, pY = boxY + 15;
float bulletX = boxX + 10, bulletY = boxY + 10;
float bSpeedX = 0.7, bSpeedY = 0.7;
const int boneW = 11, boneH = 11;

void setup() {
    auto cfg = M5.config();
    M5Cardputer.begin(cfg, true);
    M5Cardputer.Display.setRotation(1);
    renderUI();
}

void renderUI() {
    M5Cardputer.Display.fillScreen(BLACK);
    
    // 1. Düşman (Papyrus)
    M5Cardputer.Display.pushImage(105, 2, 30, 44, papyrus1);
    
    // 2. Düşman Can Barı
    M5Cardputer.Display.setCursor(140, 10);
    M5Cardputer.Display.setTextColor(WHITE);
    M5Cardputer.Display.print("Papyrus");
    M5Cardputer.Display.drawRect(140, 20, 40, 3, WHITE);
    M5Cardputer.Display.fillRect(140, 20, (40 * enemyHP / 100), 3, GREEN);

    // 3. Savaş Kutusu
    M5Cardputer.Display.drawRect(boxX - 2, boxY - 2, boxW + 4, boxH + 4, WHITE);

    // 4. Oyuncu Can Barı (Aşağı çekilmiş ve hizalanmış)
    M5Cardputer.Display.setTextColor(WHITE);
    M5Cardputer.Display.setTextSize(1);
    
    // "HP" Yazısı
    M5Cardputer.Display.setCursor(65, hpY - 1); 
    M5Cardputer.Display.print("HP");
    
    // Bar Çizimi
    M5Cardputer.Display.fillRect(85, hpY - 2, 50, 8, RED); 
    M5Cardputer.Display.fillRect(85, hpY - 2, (50 * playerHP / maxPlayerHP), 8, YELLOW); 
    
    // Rakamlar (20/20)
    M5Cardputer.Display.setCursor(140, hpY - 1);
    M5Cardputer.Display.printf("%d/%d", playerHP, maxPlayerHP);

    // 5. Butonlar
    for (int i = 0; i < 4; i++) {
        int x = 10 + (i * 58);
        if (i == 0) M5Cardputer.Display.pushImage(x, bY, 50, 50, (selectedBtn == 0) ? selectfight : fight);
        else if (i == 1) M5Cardputer.Display.pushImage(x, bY, 50, 50, (selectedBtn == 1) ? selectact : act);
        else if (i == 2) M5Cardputer.Display.pushImage(x, bY, 50, 50, (selectedBtn == 2) ? selectitem : item);
        else if (i == 3) M5Cardputer.Display.pushImage(x, bY, 50, 50, (selectedBtn == 3) ? selecmercy : mercy);
    }
}

void loop() {
    M5Cardputer.update();

    if (currentState == MENU) {
        if (M5Cardputer.Keyboard.isKeyPressed(',')) { 
            selectedBtn = (selectedBtn > 0) ? selectedBtn - 1 : 3;
            M5Cardputer.Speaker.tone(1500, 40); 
            renderUI();
            delay(150);
        }
        if (M5Cardputer.Keyboard.isKeyPressed('/')) { 
            selectedBtn = (selectedBtn < 3) ? selectedBtn + 1 : 0;
            M5Cardputer.Speaker.tone(1500, 40);
            renderUI();
            delay(150);
        }
        
        if (M5Cardputer.Keyboard.isKeyPressed(' ')) {
            M5Cardputer.Speaker.tone(800, 120);
            
            if (selectedBtn == 0) { // FIGHT
                enemyHP -= 20; 
                currentText = "AH! KEMIKLERIM!";
                if (enemyHP <= 0) { currentState = WON; stateTimer = millis(); return; }
            }
            else if (selectedBtn == 1) currentText = "BANA MI BAKTIN?";
            else if (selectedBtn == 2) { // ITEM
                if (hasSpaghetti) {
                    playerHP = maxPlayerHP;
                    hasSpaghetti = false;
                    currentText = "SPAGETTI YENDI!";
                    M5Cardputer.Speaker.tone(1000, 200);
                } else {
                    currentText = "HIC ITEM KALMADI...";
                }
            }
            else if (selectedBtn == 3) { // MERCY
                currentText = "DEMEK MERHAMET?";
                currentState = SPARED;
                stateTimer = millis();
                return;
            }
            
            currentState = DIALOG;
            stateTimer = millis();
            M5Cardputer.Display.fillRect(boxX, boxY, boxW, boxH, BLACK);
            renderUI(); 
        }
    } 
    
    else if (currentState == DIALOG) {
        M5Cardputer.Display.setCursor(boxX + 2, boxY + 12);
        M5Cardputer.Display.setTextColor(WHITE);
        M5Cardputer.Display.print(currentText);
        
        if (millis() - stateTimer > 1800) {
            currentState = DEFENSE;
            stateTimer = millis();
            M5Cardputer.Display.fillRect(boxX, boxY, boxW, boxH, BLACK);
        }
    } 

    else if (currentState == DEFENSE) {
        M5Cardputer.Display.fillRect(pX, pY, 7, 7, BLACK);
        M5Cardputer.Display.fillRect(bulletX, bulletY, boneW, boneH, BLACK);

        if (M5Cardputer.Keyboard.isKeyPressed(';')) pY -= 3.0; 
        if (M5Cardputer.Keyboard.isKeyPressed('.')) pY += 3.0; 
        if (M5Cardputer.Keyboard.isKeyPressed(',')) pX -= 3.0; 
        if (M5Cardputer.Keyboard.isKeyPressed('/')) pX += 3.0; 

        if (pX < boxX + 1) pX = boxX + 1;
        if (pX > boxX + boxW - 8) pX = boxX + boxW - 8;
        if (pY < boxY + 1) pY = boxY + 1;
        if (pY > boxY + boxH - 8) pY = boxY + boxH - 8;

        bulletX += bSpeedX; bulletY += bSpeedY;
        if (bulletX <= boxX || bulletX >= boxX + boxW - boneW) bSpeedX *= -1;
        if (bulletY <= boxY || bulletY >= boxY + boxH - boneH) bSpeedY *= -1;

        M5Cardputer.Display.pushImage(pX, pY, 7, 7, heart);
        M5Cardputer.Display.pushImage(bulletX, bulletY, boneW, boneH, bone);

        if (abs(pX - bulletX) < 8 && abs(pY - bulletY) < 8) {
            M5Cardputer.Speaker.tone(120, 30);
            playerHP -= 1;
            renderUI(); 
            if (playerHP <= 0) {
                playerHP = 20; hasSpaghetti = true;
                currentState = MENU;
                M5Cardputer.Power.deepSleep(); // Ölünce uyku modu
            }
        }

        if (millis() - stateTimer > 5000) { 
            currentState = MENU;
            pX = boxX + 45; pY = boxY + 15;
            renderUI();
        }
    }

    else if (currentState == SPARED) {
        M5Cardputer.Display.setCursor(boxX + 2, boxY + 12);
        M5Cardputer.Display.setTextColor(YELLOW);
        M5Cardputer.Display.print(currentText);
        if (millis() - stateTimer > 2500) { currentState = MENU; renderUI(); }
    }

    else if (currentState == WON) {
        M5Cardputer.Display.fillScreen(BLACK);
        M5Cardputer.Display.pushImage(40, 0, 157, 139, mrpenis);
        M5Cardputer.Speaker.tone(1200, 400);
        delay(3000);
        enemyHP = 100; playerHP = 20; hasSpaghetti = true; currentState = MENU; renderUI();
    }
    delay(15);
}