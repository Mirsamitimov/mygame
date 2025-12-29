#ifndef PLAYER_H
#define PLAYER_H

#define INVENTORY_SIZE 20

typedef struct {
    char name[32];
    int hp;
    int maxhp;
    int atk;
    int def;
    int coins;
    int xp;
    int xpToNextLevel;
    int level;
    
    // Предметы
    int potionsSmall;
    int potionsBig;       
    
    // Инвентарь
    int inventoryCount;   
    char inventory[INVENTORY_SIZE][32]; 

    // Экипировка и флаги
    int hasHeroSword;       
    int hasBaseSword;       
    int hasBaseArmor;       
    int upgradeLevelSword;  
    int upgradeLevelArmor;  

    // Сюжетные флаги
    int knowsSadMan;        
    int knowsWoman;         
    int blacksmithUnlocked; 
    int aleDrankCount;      
    int introBarnabyDone;   

    // Статус
    int isDay;      // 1 = День, 0 = Ночь
    int hangover;   // 1 = Похмелье
    int rage;       // Ярость
    int maxRage;

    // Прогресс
    int maxUnlockedMission; // 1=Swamp, 2=Mansion, 3=Cave
    int elaraQuestStatus;   // 0=NotStarted, 1=Active, 2=Done
    
    // ВЫНОСЛИВОСТЬ (Новое)
    int dailyHuntCount;     

} Player;

void initPlayer(Player* p, const char* name);
void addXp(Player* p, int amount);
void playerLevelUp(Player* p);
Player createNewHero(void); 

#endif