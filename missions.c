#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "missions.h"
#include "color.h"
#include "utils.h"

#define TEXT_SPEED 20
#define EVENT_ENEMY 1
#define EVENT_TRAP  2
#define EVENT_BOSS  3

// Prototypes
static void runRottingSwamp(Player* hero);
static void runHauntedMansion(Player* hero);
static void runCrystalCave(Player* hero);
static void startSwampRaid(Player* hero);

static int roll_d6(void) { return (rand() % 6) + 1; }

static void drawBar(const char* label, int current, int max, const char* color) {
    if (current < 0) current = 0;
    int safeMax = (max <= 0) ? 100 : max; 
    printf("%s: %s[", label, color);
    int segments = 10;
    int filled = (current * segments) / safeMax;
    if (filled > 10) filled = 10;
    for (int i = 0; i < segments; i++) {
        if (i < filled) printf("#");
        else printf("-");
    }
    printf("] %d/%d" RESET "\n", current, max);
}

static void respawnPlayer(Player* hero) {
    print_typewriter(RED "\n...Darkness takes you..." RESET, 40);
    print_typewriter(CYAN "You wake up in the village. Tired. Broken." RESET, 40);
    
    hero->hp = 1;
    hero->isDay = 1; 
    hero->dailyHuntCount = 0; 
    
    int lostCoins = hero->coins / 2;
    hero->coins -= lostCoins;
    printf(RED "Penalty: Lost %d Coins.\n" RESET, lostCoins);
    
    print_typewriter("Press any key...", 0);
    getchar(); while(getchar() != '\n'); 
}

static int tryUseHealingPotion(Player* hero) {
    if (hero->potionsSmall <= 0) { print_typewriter(RED "No potions!" RESET, TEXT_SPEED); return 0; }
    int heal = roll_d6() + 10;
    hero->potionsSmall--;
    hero->hp += heal;
    if (hero->hp > hero->maxhp) hero->hp = hero->maxhp;
    printf(GREEN "Healed %d HP.\n" RESET, heal);
    return 1;
}

static void battleNormalFight(Player* hero, const char* enemyName, int enemyMaxHP, int enemyDamage, int minCoins, int maxCoins, int xpReward, int* killedEnemy) {
    *killedEnemy = 0;
    int enemyHP = enemyMaxHP;
    int effectiveAtk = hero->atk;
    if (hero->hangover) effectiveAtk -= 2;
    if (effectiveAtk < 1) effectiveAtk = 1;

    printf(RED "\nBattle: %s (HP: %d, Atk: %d)\n" RESET, enemyName, enemyMaxHP, enemyDamage);

    while (hero->hp > 0 && enemyHP > 0) {
        printf("\n");
        drawBar("YOU", hero->hp, hero->maxhp, GREEN);
        printf("ENEMY: %s [%d/%d]\n", enemyName, enemyHP, enemyMaxHP);
        
        printf("1. Attack  2. Block  3. Potion\n");
        print_prompt("Act: ", TEXT_SPEED);
        int c;
        if (scanf("%d", &c) != 1) { while(getchar() != '\n'); continue; }

        if (c == 1) { 
            int roll = roll_d6();
            int dmg = roll + effectiveAtk - 2; 
            if (dmg < 1) dmg = 1;
            if (roll == 6) { dmg *= 2; printf(YELLOW "CRITICAL!\n" RESET); }
            enemyHP -= dmg;
            hero->rage += 10;
            printf("You hit for %d dmg.\n", dmg);
        }
        else if (c == 2) { printf("Blocking stance.\n"); }
        else if (c == 3) { if (!tryUseHealingPotion(hero)) continue; }

        if (enemyHP <= 0) {
            print_typewriter(GREEN "Victory!" RESET, TEXT_SPEED);
            int coins = minCoins;
            if (maxCoins > minCoins) coins += (rand() % (maxCoins - minCoins + 1));
            
            char rewardMsg[64];
            sprintf(rewardMsg, "Loot: %d coins, %d XP.", coins, xpReward);
            print_typewriter(rewardMsg, TEXT_SPEED);
            hero->coins += coins; 
            addXp(hero, xpReward);
            *killedEnemy = 1;
            return;
        }

        int dmgTaken = enemyDamage - hero->def;
        if (c == 2) { dmgTaken /= 2; printf(CYAN "Blocked!\n" RESET); }
        if (dmgTaken < 1) dmgTaken = 1;
        
        hero->hp -= dmgTaken;
        printf("%s hits you for %d.\n", enemyName, dmgTaken);
        if (hero->hp <= 0) return;
    }
}

static void encounterRandomEnemy(Player* hero) {
    int roll = rand() % 100;
    int killed = 0;

    if (roll < 30) {
        print_typewriter(YELLOW "A starving Wild Dog jumps from the bushes!" RESET, 20);
        battleNormalFight(hero, "Wild Dog", 6, 1, 0, 0, 15, &killed);
    } 
    else if (roll < 60) {
        print_typewriter(YELLOW "A Goblin scavenger tries to stab you!" RESET, 20);
        battleNormalFight(hero, "Goblin", 8, 2, 2, 2, 20, &killed);
    }
    else if (roll < 85) {
        print_typewriter(YELLOW "A Skeleton rises from the mud!" RESET, 20);
        battleNormalFight(hero, "Skeleton", 10, 2, 4, 4, 30, &killed);
    }
    else {
        print_typewriter(RED "An Orc soldier blocks your path!" RESET, 20);
        battleNormalFight(hero, "Orc", 12, 4, 6, 6, 40, &killed);
    }
}

static void encounterTrap(Player* hero) {
    print_typewriter(MAGENTA "\n[TRAP] Poisonous Bog!" RESET, 20);
    printf("Press Enter to roll dice (Target: 4+)...\n");
    getchar(); while(getchar() != '\n'); 

    int roll = roll_d6();
    printf(CYAN "Rolled: %d\n" RESET, roll);

    if (roll >= 4) {
        print_typewriter(GREEN "Success! You found solid ground." RESET, 20);
    } else {
        int dmg = (rand() % 6) + 1; 
        hero->hp -= dmg;
        printf(RED "Failed! Took %d DMG.\n" RESET, dmg);
    }
}

static void encounterBoss(Player* hero, int bossCount) {
    int killed = 0;
    char* name = "Orc General";
    if (bossCount == 1) name = "Grash the Bound";
    if (bossCount == 2) name = "Vor'Rak Bonebreaker";
    if (bossCount == 3) name = "Maela the Ash-Wind";

    char msg[128];
    sprintf(msg, RED "\n[BOSS] %s steps forward!" RESET, name);
    print_typewriter(msg, 30);
    battleNormalFight(hero, name, 16, 3, 12, 12, 100, &killed);
}

static void startSwampRaid(Player* hero) {
    print_typewriter(CYAN "\nENTERING THE ROTTING SWAMP (RAID)..." RESET, 30);
    
    // Фиксированный массив: 3 Босса, 2 Ловушки, 5 Врагов
    int dungeon[10] = {EVENT_BOSS, EVENT_BOSS, EVENT_BOSS, EVENT_TRAP, EVENT_TRAP, 
                       EVENT_ENEMY, EVENT_ENEMY, EVENT_ENEMY, EVENT_ENEMY, EVENT_ENEMY};
    
    // Перемешивание
    for (int i = 0; i < 10; i++) {
        int r = rand() % 10;
        int temp = dungeon[i];
        dungeon[i] = dungeon[r];
        dungeon[r] = temp;
    }

    int currentBossCount = 0;
    for (int i = 0; i < 10; i++) {
        printf(YELLOW "\n--- ROOM %d/10 ---\n" RESET, i + 1);
        if (hero->hp <= 0) { respawnPlayer(hero); return; }

        int event = dungeon[i];
        if (event == EVENT_ENEMY) encounterRandomEnemy(hero);
        else if (event == EVENT_TRAP) encounterTrap(hero);
        else if (event == EVENT_BOSS) {
            currentBossCount++;
            encounterBoss(hero, currentBossCount);
        }

        if (hero->hp <= 0) { respawnPlayer(hero); return; }
        if (i < 9) {
            print_typewriter("Press Enter...", 0);
            while(getchar() != '\n'); getchar(); 
        }
    }

    print_typewriter(GREEN "\n>>> MISSION COMPLETED! <<<" RESET, 30);
    if (hero->maxUnlockedMission < 2) {
        hero->maxUnlockedMission = 2; 
        print_typewriter(GREEN ">>> NEW AREA UNLOCKED: Haunted Mansion <<<" RESET, 30);
    }
}

void runMission(Player* hero, int missionId) {
    if (hero->hangover) print_typewriter(RED "Massive hangover! (-2 Atk)" RESET, 30);

    switch (missionId) {
        case MISSION_SWAMP:     runRottingSwamp(hero); break;
        case MISSION_MANSION:   runHauntedMansion(hero); break;
        case MISSION_CAVE:      runCrystalCave(hero); break;
        default: print_typewriter("Unknown mission.", TEXT_SPEED); break;
    }

    if (hero->hangover) {
        hero->hangover = 0;
        print_typewriter(GREEN "Hangover faded." RESET, 30);
    }
}

static void runRottingSwamp(Player* hero) {
    print_typewriter("\n--- Rotting Swamp (Lvl 1) ---", TEXT_SPEED);
    
    while(1) {
        int maxHunts = 999;
        if (hero->level == 1) maxHunts = 5;
        else if (hero->level == 2) maxHunts = 10;

        printf("\n1. Hunt Stragglers (Farm) [Stamina: %d/%d]\n", hero->dailyHuntCount, maxHunts);
        printf("2. START RAID (10 Rooms - 3 Generals) [Hard]\n");
        printf("3. Search for Locket (Quest)\n");
        printf("4. Leave\n");
        print_prompt("Choice: ", TEXT_SPEED);

        int c;
        if (scanf("%d", &c) != 1) { while(getchar() != '\n'); continue; }

        if (c == 4) break;
        
        if (c == 1) { // HUNT
            if (hero->dailyHuntCount >= maxHunts) {
                print_typewriter(RED "Too tired. Rest in Village." RESET, 30);
            } else {
                encounterRandomEnemy(hero);
                if (hero->hp > 0) hero->dailyHuntCount++; 
                else return; 
            }
        }
        else if (c == 2) { // RAID
            startSwampRaid(hero);
            if (hero->hp <= 0) return;
        }
        else if (c == 3) { // QUEST
            if (hero->elaraQuestStatus == 1) {
                print_typewriter(RED "A Mud Ghoul rises!" RESET, 30);
                int killed = 0;
                battleNormalFight(hero, "Mud Ghoul", 40, 6, 50, 60, 50, &killed);
                if (hero->hp > 0 && killed) {
                    print_typewriter(GREEN "Found Silver Locket!" RESET, 30);
                    hero->elaraQuestStatus = 2; 
                } else if (hero->hp <= 0) { respawnPlayer(hero); return; }
            } else {
                print_typewriter("Nothing here.", 20);
            }
        }
    }
}

static void runHauntedMansion(Player* hero) {
    print_typewriter(RED "Under Construction..." RESET, 30);
}

static void runCrystalCave(Player* hero) {
     print_typewriter(RED "Under Construction..." RESET, 30);
}