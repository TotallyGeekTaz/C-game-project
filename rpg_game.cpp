#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

void pauseMenu(bool &gameRunning) {
    cout << "\n--- GAME PAUSED ---\n";
    cout << "Type 'resume' or 'quit': ";
    string choice;
    cin >> choice;

    if (choice == "quit") {
        gameRunning = false;
    }
}

int main() {
    srand(time(0));

    // PROMPT 1
    string name;
    cout << "Enter your name: ";
    cin >> name;

    // PROMPT 2
    int difficulty;
    cout << "Choose difficulty (1 Easy, 2 Normal, 3 Hard): ";
    cin >> difficulty;

    float enemyHPmult = 1.0;
    float enemyDMGmult = 1.0;

    if (difficulty == 1) {
        enemyHPmult = 0.8;
        enemyDMGmult = 0.7;
    }
    else if (difficulty == 2) {
        enemyHPmult = 1.0;
        enemyDMGmult = 1.0;
    }
    else {
        enemyHPmult = 1.1;   // reduced from before
        enemyDMGmult = 1.1;  // reduced from before
    }

    int playerHP = 300;
    int maxHP = 300;
    int fuegoHP = 450;
    int wolfsonHP = 600;

    int gold = 20;
    int level = 1;
    int weaponDamage = 20;

    bool gameRunning = true;

    cout << "\nTeam: Fuego (high attack) and Wolfson (high defense)\n";

    while (playerHP > 0 && gameRunning) {

        cout << "\n--- LEVEL " << level << " ---\n";

        int enemyHP = (80 + level * 10) * enemyHPmult;
        cout << "An enemy appears.\n";

        // PROMPT 3
        cout << "Visit shop? (yes/no): ";
        string shop;
        cin >> shop;

        if (shop == "yes") {
            cout << "Gold: " << gold << "\n";
            cout << "1 Heal (10)\n2 Upgrade (+5 dmg) (15)\n";

            // PROMPT 4
            int choice;
            cin >> choice;

            if (choice == 1 && gold >= 10) {
                playerHP = min(playerHP + 50, maxHP);
                gold -= 10;
                cout << "You healed.\n";
            }
            else if (choice == 2 && gold >= 15) {
                weaponDamage += 5;
                gold -= 15;
                cout << "Weapon upgraded.\n";
            }
            else {
                cout << "Invalid choice.\n";
            }
        }

        bool rpsUsed = false;
        float playerMult = 1.0;
        float enemyMult = 1.0;

        bool stunned = false;

        while (enemyHP > 0 && playerHP > 0 && gameRunning) {

            cout << "\nHP -> You:" << playerHP
                 << " | Fuego:" << fuegoHP
                 << " | Wolfson:" << wolfsonHP
                 << " | Enemy:" << enemyHP << "\n";

            if (stunned) {
                cout << "You are stunned.\n";
                stunned = false;
            }
            else {

                if (!rpsUsed) {
                    cout << "Rock Paper Scissors? (yes/no): ";
                    string rps;
                    cin >> rps;

                    if (rps == "yes") {
                        string options[3] = {"rock","paper","scissors"};
                        string p,e;

                        cout << "Pick: ";
                        cin >> p;

                        e = options[rand()%3];
                        cout << "Enemy chose: " << e << "\n";

                        if (p == e) {
                            cout << "Tie.\n";
                        }
                        else if (
                            (p=="rock"&&e=="scissors")||
                            (p=="paper"&&e=="rock")||
                            (p=="scissors"&&e=="paper")
                        ){
                            cout << "You win. Double damage.\n";
                            playerMult = 2.0;
                        } else {
                            cout << "You lose. Enemy damage increased.\n";
                            enemyMult = 1.5; // reduced from 2.0
                        }
                    } else {
                        enemyMult = 1.2; // smaller penalty
                    }

                    rpsUsed = true;
                }

                // PROMPT 5
                cout << "Action (attack/heal/pause): ";
                string action;
                cin >> action;

                if (action == "pause") {
                    pauseMenu(gameRunning);
                    if (!gameRunning) break;
                    continue;
                }

                if (action == "attack") {
                    int dmg = (rand()%weaponDamage + 10) * playerMult;
                    enemyHP -= dmg;
                    cout << "You dealt " << dmg << " damage.\n";
                }
                else if (action == "heal") {
                    int heal = rand()%30 + 20;
                    playerHP = min(playerHP + heal, maxHP);
                    cout << "You healed " << heal << ".\n";
                }
            }

            // Teammates attack
            if (fuegoHP > 0) {
                int fuegoDmg = rand()%20 + 15;
                enemyHP -= fuegoDmg;
                cout << "Fuego attacks for " << fuegoDmg << ".\n";
            }

            if (wolfsonHP > 0) {
                int wolfDmg = rand()%10 + 5;
                enemyHP -= wolfDmg;
                cout << "Wolfson attacks for " << wolfDmg << ".\n";
            }

            // Enemy attack (SAFE targeting)
            if (enemyHP > 0) {

                int aliveTargets[3];
                int count = 0;

                if (playerHP > 0) aliveTargets[count++] = 0;
                if (fuegoHP > 0) aliveTargets[count++] = 1;
                if (wolfsonHP > 0) aliveTargets[count++] = 2;

                int target = aliveTargets[rand()%count];

                int dmg = (rand()%15 + 8) * enemyDMGmult * enemyMult;

                if (target == 2) {
                    dmg *= 0.7; // Wolfson defense
                }

                if (target == 0) {
                    playerHP -= dmg;
                    cout << "Enemy hits you for " << dmg << ".\n";
                }
                else if (target == 1) {
                    fuegoHP -= dmg;
                    cout << "Enemy hits Fuego for " << dmg << ".\n";
                }
                else {
                    wolfsonHP -= dmg;
                    cout << "Enemy hits Wolfson for " << dmg << ".\n";
                }
            }
        }

        if (!gameRunning) break;

        if (playerHP > 0) {
            cout << "Enemy defeated.\n";
            gold += rand()%20 + 10;
            level++;
        }
    }

    cout << "\nGame Over. Level reached: " << level << "\n";
    return 0;
}