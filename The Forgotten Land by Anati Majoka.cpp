#include <iostream>
#include <cstdlib>  // rand(), srand()
#include <ctime>    // time()
#include <string>
using namespace std;

int lives = 10;
int gold = 5;  // starting gold for gambling and buying info
int path;
int choice1, choice2, choice3, choice4, choice5;
bool hasGoblinRepellent = false;
bool helpedVillage = false;

void game1();
void shortcut();
void longPath();
void hutNight();
void barScene();
void drinkingContest();
void combatHobgoblins();
void gamblingGame();
void village();
void puzzle();
void ending();

void shortcut()
{
    cout << "\nYou have chosen to take the shortcut path!!" << endl;
    cout << "******************" << endl;
    cout << "As you walk down the short path, a strange man comes out of the shadows and offers to help you with a devious smile." << endl;
    cout << "Enter 1 to ignore the man and walk away" << endl;
    cout << "Enter 2 to answer the man" << endl;
    cin >> choice2;

    switch (choice2)
    {
    case 1:
        lives -= 4;
        cout << "You choose to ignore the man and walk away... then a Goblin attacks you!" << endl;
        cout << "The man had Goblin repellent that could have helped you." << endl;
        cout << "You lost 4 lives!" << endl;
        cout << "You have " << lives << " lives left." << endl;
        cout << "You have to return to the start." << endl << endl;
        game1();
        break;

    case 2:
        cout << "You made the right choice! The man gives you Goblin repellent." << endl;
        hasGoblinRepellent = true;
        cout << "You come across a village and meet the gatekeeper." << endl;
        village();
        break;

    default:
        cout << "Invalid choice. Please try again." << endl;
        shortcut();
    }
}

void hutNight()
{
    cout << "\nYou decide to spend the night at the abandoned hut." << endl;
    cout << "As you fall asleep, a couple of Goblins sneak in..." << endl;
    cout << "They start tearing your body apart and play with your remains as they feast on your warm organs." << endl;
    cout << "You have died." << endl;
    cout << "Game Over." << endl;
}

void drinkingContest()
{
    cout << "\nYou accept the drinking contest challenge from the rowdy Dwarf." << endl;
    cout << "The contest is simple: take turns drinking mystical ale. If you lose, you lose 3 lives." << endl;
    cout << "Ready? (Enter 1 to play, 2 to back out)" << endl;
    cin >> choice4;

    if (choice4 == 1)
    {
        srand(time(0));
        int playerScore = rand() % 6 + 1;
        int dwarfScore = rand() % 6 + 1;

        cout << "You roll a dice and get: " << playerScore << endl;
        cout << "Dwarf rolls a dice and gets: " << dwarfScore << endl;

        if (playerScore >= dwarfScore)
        {
            cout << "You win the contest! The bar cheers for you." << endl;
            cout << "The bartender shares valuable information about the kingdom ahead." << endl;
            gold += 3;
            cout << "You also earn 3 gold! Total gold: " << gold << endl;
        }
        else
        {
            lives -= 3;
            cout << "You lose the contest and feel dizzy from the ale." << endl;
            cout << "You lost 3 lives! Lives left: " << lives << endl;
            if (lives <= 0)
            {
                cout << "You collapse on the floor and never wake up." << endl;
                cout << "Game Over." << endl;
                return;
            }
            cout << "Some Hobgoblins nearby laugh at your defeat and challenge you!" << endl;
            combatHobgoblins();
        }
    }
    else if (choice4 == 2)
    {
        cout << "You try to back out, but the Hobgoblins nearby don't like that." << endl;
        cout << "They challenge you to a fight!" << endl;
        combatHobgoblins();
    }
    else
    {
        cout << "Invalid choice. Try again." << endl;
        drinkingContest();
    }
}

void combatHobgoblins()
{
    cout << "\nCombat begins against 2 Hobgoblins!" << endl;
    int hobgoblinHealth = 5;
    int playerHealth = lives;
    int attackChoice;

    while (hobgoblinHealth > 0 && playerHealth > 0)
    {
        cout << "Choose your attack: 1) Sword Slash  2) Magic Spell" << endl;
        cin >> attackChoice;

        if (attackChoice == 1)
        {
            cout << "You swing your sword at a Hobgoblin." << endl;
            int damage = rand() % 3 + 1;
            hobgoblinHealth -= damage;
            cout << "You deal " << damage << " damage." << endl;
        }
        else if (attackChoice == 2)
        {
            cout << "You cast a magic spell at a Hobgoblin." << endl;
            int damage = rand() % 4 + 1;
            hobgoblinHealth -= damage;
            cout << "You deal " << damage << " magic damage." << endl;
        }
        else
        {
            cout << "Invalid attack! You lose your turn." << endl;
        }

        if (hobgoblinHealth <= 0)
        {
            cout << "You defeated the Hobgoblins!" << endl;
            lives = playerHealth;
            cout << "You have " << lives << " lives remaining." << endl;
            return;
        }

        int hobgoblinAttack = rand() % 3 + 1;
        playerHealth -= hobgoblinAttack;
        cout << "The Hobgoblins attack you for " << hobgoblinAttack << " damage." << endl;

        if (playerHealth <= 0)
        {
            cout << "You have been defeated by the Hobgoblins." << endl;
            cout << "Game Over." << endl;
            exit(0);
        }
        else
        {
            cout << "Your remaining health: " << playerHealth << endl;
        }
    }
}

void gamblingGame()
{
    cout << "\nWelcome to the gambling table!" << endl;
    cout << "You have " << gold << " gold." << endl;
    cout << "You can bet some gold on a dice roll. If you roll higher than the dealer, you double your bet!" << endl;
    cout << "Enter your bet (0 to leave): ";
    int bet;
    cin >> bet;

    if (bet == 0)
    {
        cout << "You leave the gambling table." << endl;
        barScene();
        return;
    }

    if (bet > gold)
    {
        cout << "You don't have that much gold! Try again." << endl;
        gamblingGame();
        return;
    }

    srand(time(0));
    int playerRoll = rand() % 6 + 1;
    int dealerRoll = rand() % 6 + 1;

    cout << "You roll a " << playerRoll << endl;
    cout << "Dealer rolls a " << dealerRoll << endl;

    if (playerRoll > dealerRoll)
    {
        gold += bet;
        cout << "You win! Your gold is now " << gold << endl;
    }
    else if (playerRoll < dealerRoll)
    {
        gold -= bet;
        cout << "You lose! Your gold is now " << gold << endl;
        if (gold <= 0)
        {
            cout << "You have lost all your gold!" << endl;
        }
    }
    else
    {
        cout << "It's a tie! No gold lost or won." << endl;
    }

    gamblingGame(); // allow multiple rounds
}

void puzzle()
{
    cout << "\nYou arrive at the village square where an ancient locked chest awaits." << endl;
    cout << "To open it, you must answer the riddle of the elders:" << endl;
    cout << "'I speak without a mouth and hear without ears. I have nobody, but I come alive with wind. What am I?'" << endl;
    cout << "Enter your answer: ";
    string answer;
    cin.ignore();
    getline(cin, answer);

    // Simple check ignoring case (not case sensitive)
    for (auto & c: answer) c = tolower(c);

    if (answer == "echo")
    {
        cout << "Correct! The chest opens revealing a magical amulet." << endl;
        cout << "This amulet protects you from one deadly attack in the future." << endl;
        helpedVillage = true;
    }
    else
    {
        cout << "Wrong answer. The chest remains locked." << endl;
    }
}

void village()
{
    cout << "\nYou enter the village. The people are wary but desperate." << endl;
    cout << "The gatekeeper offers you a task: solve the ancient riddle to help protect the village." << endl;
    puzzle();

    cout << "\nDo you want to visit the local tavern for info and gambling? (1 for Yes, 2 for No)" << endl;
    cin >> choice5;

    if (choice5 == 1)
    {
        barScene();
    }
    else
    {
        cout << "You decide to leave the village and continue your journey." << endl;
        ending();
    }
}

void barScene()
{
    cout << "\nYou stumble across a lively bar filled with different species:" << endl;
    cout << "- A Centaur" << endl;
    cout << "- A Pigman" << endl;
    cout << "- Hobgoblins" << endl;
    cout << "- Dwarves" << endl;
    cout << "You approach the bartender and ask: 'What's this place?'" << endl;
    cout << "The bartender pulls his hand towards you in a gesture, expecting something in exchange for information." << endl;

    cout << "What do you do?" << endl;
    cout << "Enter 1 to threaten the bartender into giving you answers." << endl;
    cout << "Enter 2 to tell him you have no funds to pay him." << endl;
    cout << "Enter 3 to gamble some gold to earn info." << endl;
    cout << "Enter 4 to leave the bar." << endl;
    cin >> choice3;

    switch (choice3)
    {
    case 1:
        cout << "You threaten the bartender, showing you mean business." << endl;
        cout << "He narrows his eyes but eventually shares some valuable information about the nearby kingdom and dangers ahead." << endl;
        gold += 2;
        cout << "You also earn 2 gold for your boldness! Total gold: " << gold << endl;
        ending();
        break;

    case 2:
        cout << "You admit you have no funds to pay." << endl;
        cout << "The bartender smirks and says, 'Information's not free here, friend. Maybe you can earn it somehow?'" << endl;
        cout << "Suddenly, a rowdy Dwarf challenges you to a drinking contest to earn your information." << endl;
        drinkingContest();
        ending();
        break;

    case 3:
        gamblingGame();
        ending();
        break;

    case 4:
        cout << "You leave the bar and continue your journey." << endl;
        ending();
        break;

    default:
        cout << "Invalid choice. Please try again." << endl;
        barScene();
    }
}

void longPath()
{
    cout << "\nYou chose the long and safe path." << endl;
    cout << "You take a walk and stumble across an abandoned hut." << endl;
    cout << "Inside, you find some food and new clothes to change into." << endl;
    cout << "Do you:" << endl;
    cout << "Enter 1 to spend the night at the hut." << endl;
    cout << "Enter 2 to keep moving in hopes of finding civilization." << endl;
    cin >> choice1;

    switch (choice1)
    {
    case 1:
        hutNight();
        break;

    case 2:
        barScene();
        break;

    default:
        cout << "Invalid choice. Please try again." << endl;
        longPath();
    }
}

void ending()
{
    cout << "\nAs your journey comes to a close..." << endl;

    if (lives <= 0)
    {
        cout << "You have succumbed to your injuries and challenges." << endl;
        cout << "Tragic ending. The Forgotten Land claims another victim." << endl;
        return;
    }

    if (helpedVillage)
    {
        cout << "Thanks to your cleverness and bravery, the village is saved from looming danger." << endl;
        cout << "You become a celebrated hero in the Forgotten Land!" << endl;
        cout << "Heroic Ending!" << endl;
        return;
    }

    if (gold >= 10)
    {
        cout << "With your sharp luck and skill at gambling, you leave the Forgotten Land wealthy but unknown." << endl;
        cout << "Survivor Ending: Rich but a mystery." << endl;
        return;
    }

    cout << "You leave the Forgotten Land, battered but alive, your story untold." << endl;
    cout << "Survivor Ending: Just surviving." << endl;
}

void game1()
{
    cout << "**** Imagine a day in the jungle *******" << endl;
    cout << "You wake up in a new world with dragons and strange creatures." << endl;
    cout << "You take a short walk through the jungle and come across a crossroad." << endl;
    cout << "One path is filled with snakes and is a shortcut to a nearby village." << endl;
    cout << "The other path looks safe and welcoming." << endl;
    cout << "Time to make a decision." << endl;

    cout << "Enter 1 to take the shortcut" << endl;
    cout << "Enter 2 to take the long way" << endl;
    cin >> path;

    switch (path)
    {
    case 1:
        shortcut();
        break;
    case 2:
        longPath();
        break;
    default:
        cout << "Invalid choice. Please try again." << endl;
        game1();
    }
}

int main()
{
    srand(time(0));  // Initialize random seed once here
    game1();
    cout << "\nThank you for playing Forgotten Land!" << endl;
    return 0;
}
