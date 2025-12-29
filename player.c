#include <stdio.h>
#include <string.h>
#include "player.h"
#include "color.h"

void initPlayer(Player* p, const char* name) {
    strncpy(p->name, name, 31);
    p->name[31] = '\0';
    
    // Базовые статы
    p->hp = 20;
    p->maxhp = 20;
    p->atk = 2; // Базовая атака
    p->def = 0; // Базовая защита
    p->coins = 0; // Хардкорный старт (было 10)
    p->xp = 0;
    p->xpToNextLevel = 100;
    p->level = 1;
    
    p->potionsSmall = 0;
    p->potionsBig = 0;
    p->inventoryCount = 0;
    
    // Флаги экипировки
    p->hasHeroSword = 0;
    p->hasBaseSword = 0;
    p->hasBaseArmor = 0;
    p->upgradeLevelSword = 0;
    p->upgradeLevelArmor = 0;
    
    // Сюжетные флаги
    p->knowsSadMan = 0;
    p->knowsWoman = 0;
    p->blacksmithUnlocked = 1; // Кузнец доступен сразу
    p->aleDrankCount = 0;
    p->introBarnabyDone = 0;
    
    // Статус
    p->isDay = 1; 
    p->hangover = 0;
    p->rage = 0;
    p->maxRage = 100;
    
    // Прогресс
    p->maxUnlockedMission = 1; 
    p->elaraQuestStatus = 0;
    
    p->dailyHuntCount = 0;
}

Player createNewHero(void) {
    Player p;
    char name[32];
    print_typewriter(CYAN "Enter your name, hero: " RESET, 30);
    scanf("%31s", name);
    initPlayer(&p, name);
    return p;
}

void addXp(Player* p, int amount) {
    p->xp += amount;
    printf(YELLOW "Gained %d XP.\n" RESET, amount);
    if (p->xp >= p->xpToNextLevel) {
        playerLevelUp(p);
    }
}

void playerLevelUp(Player* p) {
    p->level++;
    p->xp -= p->xpToNextLevel;
    p->xpToNextLevel = p->xpToNextLevel * 2; // Сложнее качаться
    
    p->maxhp += 5; // +5 HP за уровень
    p->hp = p->maxhp;
    p->atk += 1;   // +1 Atk за уровень
    
    printf(GREEN "\n*** LEVEL UP! You are now Level %d ***\n" RESET, p->level);
    printf("Stats increased: MaxHP -> %d, Atk -> %d\n", p->maxhp, p->atk);
}