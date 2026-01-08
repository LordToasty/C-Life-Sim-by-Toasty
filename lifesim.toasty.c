#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct
{
    char name[50];

    int health;
    int hunger;
    int energy;
    int happiness;

    int money;
    int age;

    int day;
    int month;
    int year;

    int intelligence;
    int strength;
    int charisma;

    int exp;
    int level;

    int inventoryFood;
    int inventoryMedicine;

} Player;

void initPlayer(Player *p);
void showStatus(Player p);
void mainMenu(Player *p);

void eat(Player *p);
void sleepAction(Player *p);
void work(Player *p);
void study(Player *p);
void exercise(Player *p);
void hospital(Player *p);
void shop(Player *p);

void dailyUpdate(Player *p);
void randomEvent(Player *p);
void checkLevelUp(Player *p);

void saveGame(Player *p);
int loadGame(Player *p);

int main()
{
    srand(time(NULL));

    Player player;

    int choice;

    printf("1. New Game\n");
    printf("2. Load Game\n");
    printf("Choice: ");
    scanf("%d", &choice);

    if (choice == 2)
    {
        if (!loadGame(&player))
        {
            printf("No save file found. Starting new game.\n");
            initPlayer(&player);
        }
    }
    else
    {
        initPlayer(&player);
    }

    while (player.health > 0 && player.happiness > 0)
    {
        mainMenu(&player);
        dailyUpdate(&player);
        randomEvent(&player);
        checkLevelUp(&player);
    }

    printf("\nGame Over.\n");

    return 0;
}

void initPlayer(Player *p)
{
    printf("Enter your name: ");
    scanf("%s", p->name);

    p->health = 100;
    p->hunger = 100;
    p->energy = 100;
    p->happiness = 100;

    p->money = 100;
    p->age = 18;

    p->day = 1;
    p->month = 1;
    p->year = 2026;

    p->intelligence = 1;
    p->strength = 1;
    p->charisma = 1;

    p->exp = 0;
    p->level = 1;

    p->inventoryFood = 3;
    p->inventoryMedicine = 1;
}

void showStatus(Player p)
{
    printf("\n----------------------------------\n");
    printf("Name: %s\n", p.name);
    printf("Age: %d\n", p.age);
    printf("Date: %02d / %02d / %d\n", p.day, p.month, p.year);

    printf("Health: %d\n", p.health);
    printf("Hunger: %d\n", p.hunger);
    printf("Energy: %d\n", p.energy);
    printf("Happiness: %d\n", p.happiness);

    printf("Money: %d\n", p.money);
    printf("Level: %d\n", p.level);
    printf("EXP: %d\n", p.exp);

    printf("INT: %d  STR: %d  CHA: %d\n", p.intelligence, p.strength, p.charisma);

    printf("Food: %d\n", p.inventoryFood);
    printf("Medicine: %d\n", p.inventoryMedicine);
    printf("----------------------------------\n");
}

void mainMenu(Player *p)
{
    int choice;

    showStatus(*p);

    printf("\n1. Eat\n");
    printf("2. Sleep\n");
    printf("3. Work\n");
    printf("4. Study\n");
    printf("5. Exercise\n");
    printf("6. Hospital\n");
    printf("7. Shop\n");
    printf("8. Save Game\n");
    printf("9. Quit\n");
    printf("Choice: ");

    scanf("%d", &choice);

    if (choice == 1)
    {
        eat(p);
    }
    else if (choice == 2)
    {
        sleepAction(p);
    }
    else if (choice == 3)
    {
        work(p);
    }
    else if (choice == 4)
    {
        study(p);
    }
    else if (choice == 5)
    {
        exercise(p);
    }
    else if (choice == 6)
    {
        hospital(p);
    }
    else if (choice == 7)
    {
        shop(p);
    }
    else if (choice == 8)
    {
        saveGame(p);
    }
    else if (choice == 9)
    {
        exit(0);
    }
    else
    {
        printf("Invalid choice.\n");
    }
}

void eat(Player *p)
{
    if (p->inventoryFood > 0)
    {
        p->inventoryFood--;

        p->hunger += 30;
        p->health += 5;
        p->happiness += 2;

        if (p->hunger > 100) p->hunger = 100;
        if (p->health > 100) p->health = 100;
        if (p->happiness > 100) p->happiness = 100;

        printf("You ate food.\n");
    }
    else
    {
        printf("No food available.\n");
    }
}

void sleepAction(Player *p)
{
    p->energy += 40;
    p->happiness += 5;

    if (p->energy > 100) p->energy = 100;
    if (p->happiness > 100) p->happiness = 100;

    printf("You slept.\n");
}

void work(Player *p)
{
    if (p->energy < 20 || p->hunger < 20)
    {
        printf("Too tired or hungry to work.\n");
        return;
    }

    int salary = 50 + (p->level * 10);

    p->money += salary;
    p->energy -= 20;
    p->hunger -= 20;
    p->happiness -= 5;
    p->exp += 20;

    printf("You worked and earned %d money.\n", salary);
}

void study(Player *p)
{
    if (p->energy < 20)
    {
        printf("Too tired to study.\n");
        return;
    }

    p->intelligence++;
    p->energy -= 20;
    p->hunger -= 10;
    p->happiness -= 3;
    p->exp += 15;

    printf("You studied.\n");
}

void exercise(Player *p)
{
    if (p->energy < 20)
    {
        printf("Too tired to exercise.\n");
        return;
    }

    p->strength++;
    p->energy -= 20;
    p->hunger -= 15;
    p->health += 5;
    p->exp += 10;

    if (p->health > 100) p->health = 100;

    printf("You exercised.\n");
}

void hospital(Player *p)
{
    if (p->money >= 50)
    {
        p->money -= 50;
        p->health = 100;
        printf("You are fully healed.\n");
    }
    else
    {
        printf("Not enough money.\n");
    }
}

void shop(Player *p)
{
    int c;

    printf("\n1. Buy Food (20)\n");
    printf("2. Buy Medicine (50)\n");
    printf("Choice: ");
    scanf("%d", &c);

    if (c == 1)
    {
        if (p->money >= 20)
        {
            p->money -= 20;
            p->inventoryFood++;
            printf("You bought food.\n");
        }
        else
        {
            printf("Not enough money.\n");
        }
    }
    else if (c == 2)
    {
        if (p->money >= 50)
        {
            p->money -= 50;
            p->inventoryMedicine++;
            printf("You bought medicine.\n");
        }
        else
        {
            printf("Not enough money.\n");
        }
    }
}

void dailyUpdate(Player *p)
{
    p->day++;

    if (p->day > 30)
    {
        p->day = 1;
        p->month++;
    }

    if (p->month > 12)
    {
        p->month = 1;
        p->year++;
        p->age++;
    }

    p->hunger -= 5;
    p->energy -= 5;
    p->happiness -= 2;

    if (p->hunger <= 0 || p->energy <= 0)
    {
        p->health -= 10;
        printf("Your body is suffering.\n");
    }

    if (p->hunger < 0) p->hunger = 0;
    if (p->energy < 0) p->energy = 0;
    if (p->happiness < 0) p->happiness = 0;
}

void randomEvent(Player *p)
{
    int r = rand() % 10;

    if (r == 0)
    {
        printf("You got sick.\n");
        p->health -= 10;
    }
    else if (r == 1)
    {
        printf("You found money.\n");
        p->money += 50;
    }
}

void checkLevelUp(Player *p)
{
    if (p->exp >= 100)
    {
        p->exp -= 100;
        p->level++;
        p->happiness += 10;

        if (p->happiness > 100) p->happiness = 100;

        printf("Level up! You are now level %d\n", p->level);
    }
}

void saveGame(Player *p)
{
    FILE *f = fopen("save.dat", "wb");

    if (f == NULL)
    {
        printf("Failed to save.\n");
        return;
    }

    fwrite(p, sizeof(Player), 1, f);
    fclose(f);

    printf("Game saved.\n");
}

int loadGame(Player *p)
{
    FILE *f = fopen("save.dat", "rb");

    if (f == NULL)
    {
        return 0;
    }

    fread(p, sizeof(Player), 1, f);
    fclose(f);

    printf("Game loaded.\n");
    return 1;
}
