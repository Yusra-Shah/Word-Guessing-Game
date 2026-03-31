#include <iostream>
#include <string>
#include <cstdlib>
#include <iomanip>
#include <ctime>
#include <cctype>
#include <fstream>  

using namespace std;


#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"


struct Player {
    string name;
    int score;
};


Player leaderboard[1000000];  


void displayPakistaniTime() {
   
    time_t now = time(0);         
    tm *utcTime = gmtime(&now);   

   
    const int PST_OFFSET_HOURS = 5;
    utcTime->tm_hour += PST_OFFSET_HOURS;

    
    if (utcTime->tm_hour >= 24) {
        utcTime->tm_hour -= 24;
        utcTime->tm_mday++; // Increment day
    }

    // Display the adjusted time
    cout << CYAN
         << "DATE : " 
         << 1900 + utcTime->tm_year << "-"        // Year
         << 1 + utcTime->tm_mon << "-"           // Month
         << utcTime->tm_mday << " "   
		 <<"\n"           // Day
		 <<"PAKISTANI TIME :"
         << (utcTime->tm_hour % 12 == 0 ? 12 : utcTime->tm_hour % 12) // 12-hour format
         << ":" << (utcTime->tm_min < 10 ? "0" : "") << utcTime->tm_min // Zero-padded minute
         << ":" << (utcTime->tm_sec < 10 ? "0" : "") << utcTime->tm_sec // Zero-padded second
         << (utcTime->tm_hour >= 12 ? " PM" : " AM") // AM/PM
         << RESET << endl;
}

// Function to update leaderboard and save it to file
void updateLeaderboard(string playerName, int score) {
    // Find the correct position to insert the score
    for (int i = 0; i < 1000000; i++) {
        if (score > leaderboard[i].score) {
            // Shift the players down the list
            for (int j = 1000000-1; j > i; j--) {
                leaderboard[j] = leaderboard[j - 1];
            }
            // Insert the new player score
            leaderboard[i].name = playerName;
            leaderboard[i].score = score;
            break;
        }
    }

    // Save leaderboard to file
    ofstream outFile("file.txt");
    for (int i = 0; i < 1000000; i++) {
        if (!leaderboard[i].name.empty()) {
            outFile << leaderboard[i].name << " " << leaderboard[i].score << endl;
        }
    }
}

// Function to display leaderboard
void displayLeaderboard() {
    system("cls");
    cout << CYAN << setw(110) << setfill('-') << "\n";
    cout << setw(50) << "LEADERBOARD" << setw(50) << "\n";
    cout << setw(110) << setfill('-') << RESET << "\n";
    displayPakistaniTime(); // Display current time
    cout << YELLOW << setw(10) << "Rank" << setw(30) << "Player Name" << setw(20) << "Score" << RESET << endl;
    cout << setw(110) << setfill('-') << RESET << "\n";
    for (int i = 0; i < 1000000; i++) {
        if (!leaderboard[i].name.empty()) {
            cout << GREEN << setw(10) << i + 1 << setw(30) << leaderboard[i].name << setw(20) << leaderboard[i].score << RESET << endl;
        }
    }
    cout << "Press Enter to return to the main menu...";
    cin.ignore();
    cin.get();
}

// Function to clear leaderboard
void clearLeaderboard() {
    for (int i = 0; i < 1000000; i++) {
        leaderboard[i].name = "";
        leaderboard[i].score = 0;
    }
    // Save cleared leaderboard to file (empty the file)
    ofstream outFile("file.txt");
    outFile.close(); // simply empty the file
    cout << YELLOW << "Leaderboard has been cleared!" << RESET << endl;
    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

// Function to load leaderboard from file
void loadLeaderboard() {
    ifstream inFile("file.txt");
    string name;
    int score;
    int i = 0;
    while (inFile >> name >> score && i <1000000) {
        leaderboard[i].name = name;
        leaderboard[i].score = score;
        i++;
    }
}

// Function for single-player mode
void singlePlayer() {
    system("cls");
    string playerName;
    string categories[] = {"Fruits","Vegetables","Colors","Birds","Countries","Sports","Jobs","School Supplies","Modes of Transport","Body Parts","Clothing Items","Household Items","Weather","Drinks","Desserts"," Hobbies","Musical Instruments"};
    string words[18][32] = {
    {"APPLE", "BANANA", "MANGO", "ORANGE", "GRAPES", "PINEAPPLE", "WATERMELON", "PAPAYA", "STRAWBERRY", "BLUEBERRY", "RASPBERRY", "PEACH", "PEAR", "CHERRY", "KIWI", "POMEGRANATE", "GUAVA", "LEMON", "LIME", "COCONUT", "FIG", "PLUM", "LYCHEE", "APRICOT", "AVOCADO", "PASSION FRUIT", "DRAGON FRUIT", "MULBERRY", "BLACKCURRANT", "CANTALOUPE"},
    {"CARROT", "POTATO", "TOMATO", "ONION", "GARLIC", "GINGER", "CABBAGE", "CAULIFLOWER", "BROCCOLI", "SPINACH", "LETTUCE", "PEAS", "BEANS", "CUCUMBER", "ZUCCHINI", "PUMPKIN", "RADISH", "BEETROOT", "BELL PEPPER", "CHILI", "EGGPLANT", "OKRA", "TURNIP", "CELERY", "CORN", "MUSHROOM", "LEEK", "ASPARAGUS", "ARTICHOKE", "SWEET POTATO"},
    {"RED", "BLUE", "GREEN", "YELLOW", "ORANGE", "PURPLE", "PINK", "BROWN", "BLACK", "WHITE", "GRAY", "CYAN", "MAGENTA", "MAROON", "NAVY", "OLIVE", "TEAL", "LIME", "BEIGE", "IVORY", "TURQUOISE", "LAVENDER", "GOLD", "SILVER", "BRONZE", "CORAL", "PEACH", "MINT", "AQUA", "VIOLET"},
    {"SPARROW", "PIGEON", "PARROT", "PEACOCK", "CROW", "EAGLE", "OWL", "WOODPECKER", "FLAMINGO", "PENGUIN", "KINGFISHER", "SWAN", "DUCK", "CRANE", "SEAGULL", "HUMMINGBIRD", "ROBIN", "DOVE", "FALCON", "HAWK", "STORK", "CANARY", "OSTRICH", "TURKEY", "VULTURE", "CUCKOO", "PARAKEET", "MAGPIE", "HERON", "PELICAN"},
    {"PAKISTAN", "INDIA", "CHINA", "USA", "CANADA", "AUSTRALIA", "UK", "GERMANY", "FRANCE", "ITALY", "SPAIN", "JAPAN", "RUSSIA", "BRAZIL", "MEXICO", "SOUTH KOREA", "SOUTH AFRICA", "NEW ZEALAND", "TURKEY", "SAUDI ARABIA", "EGYPT", "IRAN", "ARGENTINA", "BANGLADESH", "INDONESIA", "NIGERIA", "VIETNAM", "PHILIPPINES", "MALAYSIA", "THAILAND"},
    {"CRICKET", "FOOTBALL", "BASKETBALL", "TENNIS", "BADMINTON", "BASEBALL", "HOCKEY", "VOLLEYBALL", "GOLF", "RUGBY", "SWIMMING", "TABLE TENNIS", "ATHLETICS", "BOXING", "WRESTLING", "CYCLING", "SQUASH", "KARATE", "JUDO", "SKATING", "SKIING", "SURFING", "GYMNASTICS", "ARCHERY", "FENCING", "HORSE RACING", "ROWING", "SNOOKER", "CHESS", "TAEKWONDO"},
    {"DOCTOR", "ENGINEER", "TEACHER", "LAWYER", "NURSE", "ARCHITECT", "PILOT", "SCIENTIST", "CHEF", "ACCOUNTANT", "JOURNALIST", "PHARMACIST", "ELECTRICIAN", "MECHANIC", "DESIGNER", "DENTIST", "PLUMBER", "POLICE OFFICER", "FIREFIGHTER", "SOFTWARE DEVELOPER", "DATA ANALYST", "WEB DEVELOPER", "MARKETING MANAGER", "BUSINESS ANALYST", "CIVIL ENGINEER", "GRAPHIC DESIGNER", "HR MANAGER", "SOCIAL WORKER", "PSYCHOLOGIST", "ENTREPRENEUR"},
    {"NOTEBOOK", "PENCIL", "ERASER", "PEN", "RULER", "SHARPENER", "HIGHLIGHTER", "BACKPACK", "GLUE", "SCISSORS", "PAPER", "FOLDER", "BINDER", "CRAYONS", "MARKERS", "COLORED PENCILS", "CALCULATOR", "COMPASS", "PROTRACTOR", "INDEX CARDS", "STAPLER", "TAPE", "POST-IT NOTES", "WHITEBOARD", "DRY ERASE MARKERS", "CLIPS", "FILE FOLDER", "PAPER CLIPS", "FLASH DRIVE", "STICKY NOTES"},
    {"CAR", "BUS", "BICYCLE", "TRAIN", "AIRPLANE", "BOAT", "SUBWAY", "TRUCK", "MOTORCYCLE", "HELICOPTER", "SCOOTER", "SHIP", "CABLE CAR", "TRAM", "RICKSHAW", "HORSE", "WALKING", "SKATEBOARD", "ROLLERBLADES", "FERRY", "TAXI", "LIMO", "VAN", "SUBMARINE", "HOT AIR BALLOON", "WAGON", "SEGWAY", "TROLLEY", "MONORAIL", "HORSE CARRIAGE", "ZIP LINE"},
    {"HEAD", "EYES", "EARS", "NOSE", "MOUTH", "TEETH", "TONGUE", "NECK", "SHOULDERS", "ARMS", "ELBOWS", "WRISTS", "HANDS", "FINGERS", "CHEST", "STOMACH", "BACK", "SPINE", "WAIST", "HIPS", "LEGS", "KNEES", "ANKLES", "FEET", "TOES", "FINGERNAILS", "TOENAILS", "SKIN", "HAIR", "HEART", "LUNGS"},
    {"SHIRT", "T-SHIRT", "PANTS", "JEANS", "SHORTS", "SWEATER", "JACKET", "COAT", "BLOUSE", "SKIRT", "DRESS", "SUIT", "TIE", "SCARF", "GLOVES", "HAT", "CAP", "BOOTS", "SHOES", "SNEAKERS", "SANDALS", "SLIPPERS", "SOCKS", "UNDERWEAR", "BRA", "BELT", "VEST", "CARDIGAN", "RAINCOAT", "TRACKSUIT", "PAJAMAS"},
    {"COUCH", "TABLE", "CHAIR", "LAMP", "BED", "DRESSER", "MIRROR", "BOOKSHELF", "RUG", "CURTAINS", "COFFEE TABLE", "NIGHTSTAND", "CABINET", "DISHWASHER", "WASHING MACHINE", "REFRIGERATOR", "MICROWAVE", "OVEN", "STOVE", "TOASTER", "BLENDER", "VACUUM CLEANER", "IRON", "FAN", "AIR CONDITIONER", "HEATER", "CLOCK", "TRASH CAN", "TOILET", "SHOWER", "TOWEL"},
    {"SUNNY", "CLOUDY", "RAINY", "WINDY", "SNOWY", "FOGGY", "STORMY", "CLEAR", "OVERCAST", "DRIZZLY", "MISTY", "HAIL", "THUNDERSTORM", "PARTLY CLOUDY", "BLIZZARD", "SLEET", "SHOWERS", "FREEZING RAIN", "TORNADO", "CYCLONE", "HURRICANE", "DROUGHT", "HEATWAVE", "COLD", "HUMID", "CHILLY", "BREEZY", "GALE", "LIGHTNING", "DUSTY", "SMOGGY"},
    {"WATER", "TEA", "COFFEE", "JUICE", "SODA", "LEMONADE", "MILK", "SMOOTHIE", "ENERGY DRINK", "ICED TEA", "HOT CHOCOLATE", "BEER", "WINE", "WHISKEY", "COCKTAIL", "MARGARITA", "LAGER", "CAPPUCCINO", "LATTE", "ESPRESSO", "MOCHA", "FRAPPE", "MILKSHAKE", "COCONUT WATER", "FRUIT PUNCH", "LASSI", "ICE COFFEE", "GREEN TEA", "HERBAL TEA", "GINGER ALE", "APPLE CIDER", "SPARKLING WATER"},
	{"CAKE", "PIE", "ICE CREAM", "BROWNIE", "DONUT", "CUPCAKE", "CHEESECAKE", "PUDDING", "TIRAMISU", "MACARON", "MOUSSE", "COOKIES", "ECLAIR", "BAKLAVA", "JELLY", "TRIFLE", "FUDGE", "PAVLOVA", "SUNDAE", "CHURROS", "CRÈME BRÛLÉE", "RAISIN BREAD", "SCONE", "FRUIT TART", "BANOFFEE PIE", "RICE PUDDING", "CHOCOLATE SOUFFLÉ", "CARROT CAKE", "ANGEL FOOD CAKE", "APPLE CRISP", "TART"},
	{"READING", "PAINTING", "SWIMMING", "TRAVELING", "PHOTOGRAPHY", "COOKING", "GARDENING", "KNITTING", "CYCLING", "HIKING", "DANCING", "SINGING", "WRITING", "DRAWING", "PLAYING GUITAR", "PLAYING PIANO", "RUNNING", "FISHING", "YOGA", "BAKING", "PLAYING CHESS", "BIRDWATCHING", "COLLECTING STAMPS", "VIDEO GAMING", "POTTERY", "SCRAPBOOKING", "LISTENING TO MUSIC", "WATCHING MOVIES", "CAMPING", "ROCK CLIMBING", "ARCHERY"},
	{"PIANO", "GUITAR", "VIOLIN", "DRUMS", "FLUTE", "SAXOPHONE", "TRUMPET", "CELLO", "HARP", "CLARINET", "TROMBONE", "ACCORDION", "BANJO", "BASS GUITAR", "MANDOLIN", "OBOE", "XYLOPHONE", "KEYBOARD", "MARIMBA", "DOUBLE BASS", "HARMONICA", "FRENCH HORN", "TIMPANI", "SYNTHESIZER", "BAGPIPES", "SITAR", "DIDGERIDOO", "CONGAS", "BONGO DRUMS", "ELECTRIC GUITAR", "UKULELE"}
};

    int categoryChoice, lives = 5, intermediary = 0;
    char letter;
    srand(time(0));
//do{
//system("cls");
    // Display header and prompt for player's name
    cout << CYAN << setw(110) << setfill('-') << "\n";
    cout << setw(110) << setfill('=') << "\n";
    //cout << setw(65) << "ENTER ONLY LOWERCASE LETTERS" << setw(45) << "\n";
    cout << setw(110) << setfill('-') << "\n";
    cout << setw(65) << "SINGLE PLAYER MODE" << setw(45) << "\n";
    cout << setw(113) << setfill('-') << RESET << "\n";
    cout << CYAN<< setw(113) << setfill('=') << RESET << "\n";
    cout << CYAN<< setw(113) << setfill('-') << RESET << "\n";
    displayPakistaniTime(); // Display current time
    cout << YELLOW << "Enter your name: " << RESET;
    cin.ignore();
    getline(cin, playerName); // Get player name

    // Interface for category selection
    cout << CYAN<< setw(113) << setfill('-') << RESET << "\n";
    cout << CYAN<< setw(113) << setfill('-') << RESET << "\n";;
    cout << CYAN<< setw(113) << setfill('-') << RESET << "\n";
    cout << YELLOW << "\nHello, " << playerName << "! Choose a category:\n";
    for (int i = 0; i < 17; i++) {
        cout << GREEN << i + 1 << ". " << BLUE << categories[i] << RESET << endl;
    }
    int x=0;
    do{
	
    cout << CYAN<< setw(113) << setfill('-') << RESET << "\n";
    cout << CYAN<< setw(113) << setfill('-') << RESET << "\n";
    cout<< CYAN << setw(113) << setfill('-') << RESET << "\n";
    cout << YELLOW << "Enter your choice (1-17): " << RESET;
    cin >> categoryChoice;
	x=0;
    if (cin.fail() || categoryChoice < 1 || categoryChoice > 17) {
        cout << RED << setw(110) << setfill('-') << "\n";
        cout << setw(110) << setfill('=') << "\n";
        cout  << setw(110) << setfill('-') << "\n";
        cout << setw(70) << setfill(' ') << "Invalid selection! Returning to main menu." << setw(40) << "\n";
        cout << setw(110) << setfill('-') << "\n";
        cout << setw(110) << setfill('=') << "\n";
        cout << setw(110) << setfill('-') << "\n";
        cin.clear();
        cin.ignore();
        x=1;
        //cout<<"Press enter to continue......";
        //cin.ignore();
        //sleep(5);
        //system ("pause");
        //return;
    }
}while (x==1);
    /*else
    break;
}while(true);*/
    system("cls");
    // Randomly select a word from the chosen category
    string word = words[categoryChoice-1][rand() % 30];
    int len = word.length();
    char toGuess[len];
    int count[len];
    for (int i = 0; i < len; i++)
        toGuess[i] = '_';
    for (int i = 0; i < len; i++)
        count[i] = 0;

    cout << MAGENTA << setw(113) << setfill('-') << "\n";
    cout << setw(59) << "The word has " << len << " letters." << setw(43) << "\n";
    cout << setw(115) << setfill('-') << RESET << "\n";

    // Game loop
    while (lives > 0) {
        // Display the current state of the guessed word
        for (int i = 0; i < len; i++)
            cout << GREEN << toGuess[i] << " " << RESET;
        cout << "\n\n";
        cout << MAGENTA << setw(113) << setfill('-') << "\n";
        cout << MAGENTA << setw(113) << setfill('*') << "\n";
        cout << MAGENTA << setw(113) << setfill('-') << "\n";
        cout << YELLOW << "Enter a letter: " << RESET;
        cin >> letter;
        cin.ignore();
        letter = toupper(letter);

        bool correct = false;
        for (int k = 0; k < len; k++) {
            if (word[k] == letter && count[k] == 0) {
                toGuess[k] = letter;
                count[k] = 1;
                intermediary++;
                correct = true;
            }
        }

        // If the guess was incorrect
        if (!correct) {
            lives--;
            cout << RED << setw(111)<<setfill(' ')<< "Incorrect!" << endl;
            cout << RED << setw(111)<<setfill(' ')<< "Lives remaining: " << lives << RESET << endl;
        }
        else if (correct) {
            //lives--;
            cout << GREEN << setw(113)<<setfill(' ')<< "Yay! Keep it up!!" << endl;
             cout << GREEN << setw(111)<<setfill(' ')<< "Lives remaining: " << lives << RESET << endl;
        }
		cout << MAGENTA << setw(113) << setfill('-') << "\n";
        cout << MAGENTA << setw(113) << setfill('*') << "\n";
        cout << MAGENTA << setw(113) << setfill('-') << "\n";
        // Check if the word is fully guessed
        bool wordGuessed = true;
        for (int l = 0; l < len; l++) {
            if (toGuess[l] == '_') {
                wordGuessed = false;
                break;
            }
        }

        if (wordGuessed) {
            // If the word is completely guessed, display it and the congratulatory message
            cout << GREEN << setw(113) << setfill('-') << "\n";
            cout << GREEN << setw(113) << setfill('-') << "\n";
            cout << GREEN << setw(113) << setfill('-') << "\n";
            cout << "The word is: " << word << endl; // Display the full word
            cout << GREEN << setw(113) << setfill('-') << "\n";
            cout << GREEN << setw(113) << setfill('-') << "\n";
            cout << GREEN << setw(113) << setfill('-') << "\n";
            cout << BLUE << setw(55) << "Congratulations, " << playerName << "! You guessed it!" << setw(55-16) << RESET << "\n";
            cout << BLUE << setw(113) << setfill('-') << "\n";
            cout << BLUE << setw(113) << setfill('-') << "\n";
            cout << BLUE << setw(113) << setfill('-') << "\n";
            
            // Update leaderboard with player's score
            updateLeaderboard(playerName, intermediary * 10); // Example score calculation
            system("pause");
            return; // Exit the function after player wins
        }
    }

   cout << RED << setw(116) << setfill('*') << RESET << "\n";
    cout << RED << setw(116) << setfill('-') << RESET << "\n";
    cout << RED << setw(116) << setfill('*') << RESET << "\n";
    cout << RED << setw(65)<< setfill(' ')<<"<<<<<---------Game Over! The word was: " << word <<"--------->>>>>"<< endl;
    cout << RED << setw(116) << setfill('*') << RESET << "\n";
    cout << RED << setw(116) << setfill('=') << RESET << "\n";
    cout << RED << setw(116) << setfill('*') << RESET << "\n";
    cout << RED << setw(64)<< setfill(' ') << "<<<<<<<<<<< Better luck next time " << playerName << "! >>>>>>>>>" << RESET << endl;
    cout << RED << setw(116) << setfill('*') << RESET << "\n";
    cout << RED << setw(116) << setfill('-') << RESET << "\n";
    cout << RED << setw(116) << setfill('*') << RESET << "\n";
    system("pause");
}


// Multiplayer Mode Function
void multiplayer() {
    system("cls");
    string player1, player2;
    int lives = 5, intermediary = 0;
    char letter;
    string word;

    // Beautiful Header
    cout << CYAN << setw(110) << setfill('-') << "\n";
    cout << setw(110) << setfill('=') << "\n";
    
    cout << setw(110) << setfill('-') << "\n";
    cout << setw(62) << "MULTIPLAYER MODE" << setw(48) << "\n";
    cout << CYAN << setw(110) << setfill('-') << "\n";
    //cout << setw(72) << "PLEASE ONLY USE LOWERCASE LETTERS ONLY " << setw(38) << "\n";
    cout << setw(110) << setfill('=') << "\n";
    cout << setw(110) << setfill('-') << "\n";
    displayPakistaniTime(); // Display current time
    cout << "\n";

    // Getting player names
    cout << YELLOW << "Enter name of Player 1: " << RESET;
    cin.ignore();  // Clears any leftover input buffer before taking the player name
    getline(cin, player1);
    cout << CYAN << setw(111) << setfill('*') << "\n";
    //cout << setw(113) << setfill('.') << "\n";
    cout << setw(111) << setfill('*') << "\n";
    cout << YELLOW << "Enter name of Player 2: " << RESET;
    getline(cin, player2);
    
    system("cls");

    // Player 1 enters the word for Player 2 to guess
    cout << BLUE << setw(110) << setfill('-') << "\n";
    cout << setw(110) << setfill('=') << "\n";
    cout << setw(110) << setfill('-') << "\n";
    cout << BLUE << setw(110) << setfill('-') << "\n";
    cout << setw(110) << setfill('=') << "\n";
    cout << setw(110) << setfill('-') << "\n";
    cout << BLUE <<setw(30)<< " ";
	cout<< WHITE<< player1  <<" please enter the word for " << player2 << " to guess: " << RESET;
    getline(cin, word);
    system("cls");

    int len = word.length();
    char toGuess[len];
    int count[len];
    for (int i = 0; i < len; i++)
        toGuess[i] = '_';  // Initialize the guessed word with underscores
    for (int i = 0; i < len; i++)
        count[i] = 0;  // Count array to track which letters have been guessed
        cout<< MAGENTA << setw(113)<<setfill('-')<<"\n";
        cout<< MAGENTA << setw(113)<<setfill('*')<<"\n";
cout << MAGENTA << setw(113) << setfill('-') << "\n";
    cout << setw(59) << "The word has " << len << " letters." << setw(43) << "\n";
    //cout << setw(115) << setfill('-') << RESET << "\n";
    // Display the number of letters in the word
    //cout << GREEN << "The word has " << len << " letters." << RESET << endl;

    // Main game loop for multiplayer
    while (lives > 0) {
        // Display the current state of the guessed word
        cout<< MAGENTA << setw(113)<<setfill('-')<<"\n";
        cout<< MAGENTA << setw(113)<<setfill('*')<<"\n";
		cout<<MAGENTA << setw(113)<<setfill('-')<<"\n";
        cout << "\n" << GREEN;
        for (int i = 0; i < len; i++)
            cout << toGuess[i] << " ";
        cout << RESET << "\n\n";
		
        // Player 2 guesses a letter;
        cout<< MAGENTA << setw(113)<<setfill('-')<<"\n";
        cout<< MAGENTA << setw(113)<<setfill('*')<<"\n";
		cout<<MAGENTA << setw(113)<<setfill('-')<<"\n";
        cout << YELLOW << player2 << ", enter a letter: " << RESET;
        cin >> letter;
        cin.ignore();  // Clear the input buffer

        bool correct = false;
        for (int k = 0; k < len; k++) {
            if (word[k] == letter && count[k] == 0) {
                toGuess[k] = letter;  // Update the guessed word
                count[k] = 1;  // Mark this letter as guessed
                intermediary++;
                correct = true;
            }
        }

        if (!correct) {
            lives--;
            cout << RED << setw(111)<<setfill(' ')<< "Incorrect!" << endl;
            cout << RED << setw(111)<<setfill(' ')<< "Lives remaining: " << lives << RESET << endl;
        }
         else if (correct) {
            //lives--;
            cout << GREEN << setw(113)<<setfill(' ')<< "Yay! Keep it up!!" << endl;
             cout << GREEN << setw(111)<<setfill(' ')<< "Lives remaining: " << lives << RESET << endl;
        }

        // Check if the word is completely guessed
        bool wordGuessed = true;
        for (int l = 0; l < len; l++) {
            if (toGuess[l] == '_') {
                wordGuessed = false;
                break;
            }
        }

        if (wordGuessed) {
            // Player 2 guessed the word correctly
            cout<< GREEN << setw(112)<<setfill('-')<<"\n";
    		cout << setw(112)<<setfill('=')<<"\n";
    		cout << setw(112)<<setfill('-')<<"\n";
            cout << BLUE<< setw(60)<<setfill(' ')<< " The word is: " << word << RESET << endl;
            cout<< GREEN << setw(112)<<setfill('-')<<"\n";
    		cout << setw(112)<<setfill('=')<<"\n";
    		cout << setw(112)<<setfill('-')<<"\n";
            cout << BLUE <<setw(60)<<setfill(' ')<< " Congratulations, " << player2 << " won!" << RESET << endl;
            cout<< GREEN << setw(112)<<setfill('-')<<"\n";
    		cout << setw(112)<<setfill('=')<<"\n";
    		cout << setw(112)<<setfill('-')<<"\n";
            //cout << GREEN << setw(110) << setfill('-') << "\n" << RESET;
            
            // Update leaderboard with Player 2's score
            int score = intermediary * 10;  // Example score calculation
            updateLeaderboard(player2, score);

            system("pause");
            return;  // Exit the function when Player 2 wins
        }
    }

    // If Player 2 runs out of lives, show game over message
    //cout << RED << " Game Over! The word was: " << word << RESET << endl;
    cout<< RED << setw(111)<<setfill('-')<<"\n";
    cout<< RED << setw(111)<<setfill('=')<<"\n";
    cout<< RED << setw(111)<<setfill('-')<<"\n";
    cout << RED << setw(65)<<setfill(' ')<< " Better luck next time, " << player2 << "!" << RESET << endl;
     cout << RED << setw(65) <<setfill(' ')<< " Game Over! The word was: " << word << RESET << endl;
    cout<< RED << setw(111)<<setfill('-')<<"\n";
    cout<< RED << setw(111)<<setfill('=')<<"\n";
    cout<< RED << setw(111)<<setfill('-')<<"\n";
    //cout << GREEN << setw(110) << setfill('-') << "\n" << RESET;
    system("pause");
}


int main() {
    int choice,num=0;
    // Load leaderboard from file
    loadLeaderboard();

    while (true) {
        system("cls");
        cout << CYAN << setw(115) << setfill('-') << "\n";
        cout << CYAN << setw(38) <<" ";
		cout<< WHITE <<"     WELCOME TO THE GUESSING GAME      ";
		cout<< CYAN << setw(38) << "\n";
        cout << CYAN << setw(118) << setfill('-') << RESET << "\n";
        cout << CYAN << setw(37) <<" ";
		cout<< WHITE<<"    PROJECT PRESENTED BY TECHNICAL TRIO     ";
		cout<< CYAN << setw(35) << "\n";
		cout << CYAN << setw(118) << setfill('-') << RESET << "\n";
        cout << CYAN << setw(48) <<" ";
		cout<< WHITE<<"    SECTION G      ";
		cout<< CYAN << setw(48) << "\n";
        displayPakistaniTime(); // Display current time
        cout << "\n";
        cout << YELLOW << "Select an option:\n" << RESET;
          cout<< CYAN << setw(118) << setfill('-') << RESET << "\n";
        cout << "1. Single Player Mode\n";
          cout<< CYAN << setw(118) << setfill('-') << RESET << "\n";
        cout << "2. Multiplayer Mode\n";
          cout << CYAN<< setw(118) << setfill('-') << RESET << "\n";
        cout  << "3. View Leaderboard\n";
          cout << CYAN<< setw(118) << setfill('-') << RESET << "\n";
        cout  <<"4. Clear Leaderboard\n";
          cout << CYAN<< setw(118) << setfill('-') << RESET << "\n";
        cout  <<"5. Exit\n";
        cout << YELLOW << "Enter your choice (1-5): " << RESET;
        cin >> choice;
		if (cin.fail() || choice < 1 || choice > 6)
		{
		cout << RED << setw(110) << setfill('-') << "\n";
        cout << setw(110) << setfill('=') << "\n";
        cout  << setw(110) << setfill('-') << "\n";
        cout << setw(70) << setfill(' ') << "Invalid selection! Returning to main menu." << setw(40) << "\n";
        cout << setw(110) << setfill('-') << "\n";
        cout << setw(110) << setfill('=') << "\n";
        cout << setw(110) << setfill('-') << "\n";
		cin.clear();
        cin.ignore();
		}
		else
		{
        switch (choice) {
            case 1 :
                singlePlayer();
                break;
            case 2 :
                multiplayer();
                break;
            case 3 :
                displayLeaderboard();
                break;
            case 4 :
                clearLeaderboard();
                break;
            case 5 :
                cout << CYAN << "THANK YOU PLAYING GAME GOOD BYE!" << RESET << endl;
                exit(0);
             
        }
    }
}

    

    return 0;
}
