#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

enum Choice {PAPER = 1, ROCK, SCISSORS}; 

void choiceToString (Choice);

class Player {
    private:
    string name;
    Choice currentChoice;
    int currentScore;
    
    public:
    Player (string newName){
        name = newName;
        currentScore = 0;
    }
    
    string getName(){
        return name;
    }
    
    int getScore(){
        return currentScore;
    }
    
    Choice getChoice(){
        return currentChoice;
    }
    
    void setScore(int newScore){
        currentScore = newScore;
    }
    
    void setChoice(Choice newChoice){
        currentChoice = newChoice;
    }
    
};

void mainGame (Player&, Player&, int&, bool&);
void endings (Player&, int, int, int);

/*I made most of the variables that could be int values strings for easier input validation,
specifically to avoid causing infinite loops. Then, whenever those variables needed to 
act like int values, I created a int value version of the string variable.
An example of this is the winsNeeded and winsNeededInt variables. 
*/

int main()
{
    int winCounter = 0;
    int computerOption;
    string mainMenuOption = "0", difficultyLevel = "0", winsNeeded = "0";
    string option = "0", playAgain = "0";
    string errorMessage = "ERROR: INVALID OPTION ENTERED";
    string playerName;
    bool playerLost = 0;
    cout<<"\t|ROCK PAPER SCISSORS TOURNAMENT|\n";
    cout<<"SELECT GAMEMODE:\n";
    cout<<"1 = TOURNAMENT MODE\n2 = ENDLESS MODE\n";
    cout<<"CHOICE: ";
    cin>>mainMenuOption;
    
    while (mainMenuOption !=  "1" && mainMenuOption != "2"){
        cout<<errorMessage<<endl;        
        cout<<"SELECT GAMEMODE:\n";
        cout<<"1 = TOURNAMENT MODE\n2 = ENDLESS MODE\n";
        cout<<"CHOICE: ";
        cin>>mainMenuOption;
    }
    
    if (mainMenuOption == "1"){
        cout<<"SELECT DIFFICULTY:\n";
        cout<<"1 = EASY(3 WINS)\n2 = MEDIUM(5 WINS)\n3 = HARD(7 WINS)\n";
        cout<<"CHOICE: ";
        cin>>difficultyLevel;
        
        while (difficultyLevel != "1" &&
               difficultyLevel != "2" &&
               difficultyLevel != "3"){
            cout<<errorMessage<<endl;        
            cout<<"CHOICE: ";
            cin>>difficultyLevel;
        }

        if (difficultyLevel == "1"){
            winsNeeded = "3";
        }
        
        else if (difficultyLevel == "2"){
            winsNeeded = "5";
        }
        
        else if (difficultyLevel == "3"){
            winsNeeded = "7";
        }
        
    }
    
    else if (mainMenuOption == "2"){
        winsNeeded = "1000000";
    }
    
    cout<<"ENTER NAME: ";
    cin.ignore();
    getline(cin, playerName);
    
    if (playerName == "jacob" || playerName == "Jacob"){
        cout<<"That is my name too!\n";
    }
    
    //player name is never used in tournament mode
    Player newPlayer(playerName);
    Player computerPlayer("Computer");
    
    int winsNeededInt = stoi(winsNeeded); 
    int mainMenuOptionInt = stoi(mainMenuOption); 
    
    do{
        playerLost = 0;
        winCounter = 0;

        while (playerLost == 0 && winCounter < winsNeededInt){
            cout<<"\n1 = PAPER\n2 = ROCK\n3 = SCISSORS\nChoice: ";
            cin>>option;
            
            while (option != "1" && option != "2" && option != "3"){
                cout<<errorMessage<<endl;        
                cout<<"1 -> PAPER\n2 -> ROCK\n3 -> SCISSORS\nChoice: ";
                cin>>option;
            }
            
            int optionInt = stoi(option);
            
            Choice playerChoice = static_cast<Choice>(optionInt);
            newPlayer.setChoice(playerChoice);
            srand(time(0));
            computerOption = (rand()%3)+1;
            Choice computerChoice = static_cast<Choice>(computerOption);
            computerPlayer.setChoice(computerChoice);

            cout<<"\nYOU PICKED ";
            choiceToString (playerChoice);
            cout<<"\nCOM PICKED ";
            choiceToString (computerChoice);

            mainGame(newPlayer, computerPlayer, winCounter, playerLost);
        }
        
        endings(newPlayer, mainMenuOptionInt, winsNeededInt, winCounter);
        cout<<"PLAY AGAIN? (1 = YES, 0 = NO): ";
        cin>>playAgain;
        
        while (playAgain != "0" && playAgain != "1"){
            cout<<errorMessage<<endl;        
            cout<<"PLAY AGAIN? (1 = YES, 0 = NO): ";
            cin>>playAgain;
        }
        
    }while (playAgain == "1");
    
    return 0;
}

//this converts the choice enum to a string
void choiceToString (Choice randomChoice){
    
    switch (randomChoice){
        case 1: 
        cout<<"PAPER";
        break;
        
        case 2:
        cout<<"ROCK";
        break;
        
        case 3:
        cout<<"SCISSORS";
        break;
    }
    
}

//This function determines if the player wins or loses the round
void mainGame (Player &newPlayer,
               Player &computerPlayer,
               int &winCounter,
               bool &playerLost){
                      
    int playerSelection = static_cast<int>(newPlayer.getChoice());
    int computerSelection = static_cast<int>(computerPlayer.getChoice());
    
    if (playerSelection == computerSelection){
        cout<<"\nYou tied this round\n";
        //this line isn't technically needed
        playerLost = false;
    }
    
    //all possible winning conditions
    else if ((playerSelection == 1 && computerSelection == 2) ||
             (playerSelection == 2 && computerSelection == 3) ||
             (playerSelection == 3 && computerSelection == 1)){
        cout<<"\nYou win this round\n";
        winCounter++;
        //this line isn't technically needed
        playerLost = false;
    }
    
    else {
        cout<<"\nComputer wins this round\n";
        cout<<"YOU WON "<<winCounter<<" TIMES\n";
        playerLost = true;
    }

    return;
}

void endings (Player &newPlayer, int gamemode, int wNeeded, int wCounter){
    
    if ((gamemode == 1) && (wCounter == wNeeded)){
        cout<<"***************YOU WON THE TOURNAMENT!**************\n";
    }
        
    else if(gamemode == 2){
        if (newPlayer.getScore() < wCounter){
            cout<<"***************NEW HIGH SCORE("<<newPlayer.getName()<<")***************\n";
            newPlayer.setScore(wCounter);
        }
            
        else {
            cout<<"CURRENT HIGH SCORE("<<newPlayer.getName()<<"): "<<newPlayer.getScore()<<endl;
        }
       
    }
    
    return;
}