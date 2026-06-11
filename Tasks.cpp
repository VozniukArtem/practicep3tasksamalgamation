extern "C" int printf(const char* format, ...);
extern "C" int scanf(const char* format, ...);
extern "C" void* malloc(unsigned long size);
extern "C" void free(void* ptr);
 
//-- todo list: 
//--todo1(safeguards cba)
 
//-- reinventing the wheel cos forced native :doom:
 
extern "C" void TASK_3();
extern "C" void TASK_4();
extern "C" void TASK_5();
extern "C" void TASK_6();
extern "C" void TASK_7();
extern "C" void TASK_8();
extern "C" void TASK_9();
extern "C" void TASK_10();
 
const int FirstTask = 3; //-- 3.1 3.2 google doc slop
void (*TasksIndex[])() = { TASK_3, TASK_4, TASK_5, TASK_6, TASK_7, TASK_8, TASK_9, TASK_10 };
 
int string_len(const char* text) {
    int Amount = 0;
    while (text[Amount] != '\0') {
        Amount += 1;
    }
    return Amount;
}

bool string_equals(const char* string1, const char* string2) {
    int i = 0;
    while (string1[i] != '\0' && string2[i] != '\0') {
        if (string1[i] != string2[i]) return false;
        i++;
    }
    return string1[i] == string2[i];
}
 
int array_length(char** array){
	int length = 0;
 
	while(array[length] != nullptr) {
		length += 1;
	}
 
	return length;
}
 
char* string_reverse(const char* text){
	int length = string_len(text);
    char* reversedtext = (char*)malloc(length + 1);
 
    for (int i = 0; i < length; i++) {
        reversedtext[i] = text[length - 1 - i];
    }
    reversedtext[length] = '\0';
 
	return reversedtext;
}
 
char** string_split(const char* text, const char* symbolinput){
    int length = string_len(text);
    char separationsymbol = symbolinput[0];

    int HolderCounter = 0;
    char* Holder = (char*)malloc(length + 1);

    int SeparatedPartsCounter = 0;
    char** SeparatedParts = (char**)malloc((length + 1) * sizeof(char*)); // <-- fix
    for (int i = 0; i <= length; i++) SeparatedParts[i] = nullptr;       // <-- zero it

    for(int i = 0; i < length; i++){
        char symbol = text[i];

        if(symbol == separationsymbol) {
            if(HolderCounter > 0) {
                Holder[HolderCounter] = '\0';
                SeparatedParts[SeparatedPartsCounter] = Holder;
                Holder = (char*)malloc(length + 1);
                HolderCounter = 0;
                SeparatedPartsCounter += 1;
            }
        } else {
            Holder[HolderCounter] = symbol;
            HolderCounter += 1;
        }
    }

    if(HolderCounter > 0) {
        Holder[HolderCounter] = '\0';
        SeparatedParts[SeparatedPartsCounter] = Holder;
        SeparatedPartsCounter += 1;
    }

    SeparatedParts[SeparatedPartsCounter] = nullptr;

    return SeparatedParts;
}
 
char* get_input(int mem = 0, const char* texttotype = "Enter a line.") {
	int actualmem;
 
	if (mem == 0) { //-- todo1
		actualmem = 100; //--fallback BRUTAL
	}
	else {
		actualmem = mem;
	}
 
    char* input = (char*)malloc(actualmem + 1);
 
	printf("%s ", texttotype);
	printf("[MAX INPUT LENGTH: %i]\n\n", actualmem);
	printf("Input: ");
 
	scanf(" %[^\n]", input); 
 
    int len = string_len(input);
    while (len > 0 && (input[len-1] == '\r' || input[len-1] == ' ')) {
        input[len-1] = '\0';
        len--;
    }

    printf("\n");
    return input;
}
 
int chartoint(const char* toconvert){
    int num = 0;
    for (int i = 0; toconvert[i] != '\0'; i++) {
        if (toconvert[i] >= '0' && toconvert[i] <= '9') {
            num = num * 10 + (toconvert[i] - '0');
        }
    }
    return num;
}
 
//-- coooool line
 
void printline(){
	printf("==========================================\n");
}
 
//-- main funcs(tasks ig)
 
void TASK_3() {
	char* input = get_input(200);
	char* reversedinput = string_reverse(input);
 
    printf("Reversed input: %s\n", reversedinput);
}
 
void TASK_4() {
	char* input = get_input(200);
	char* seperator = get_input(1, "Enter separation symbol.");
 
	char** splitinput = string_split(input, seperator);
 
	int length = array_length(splitinput);
 
	printf("Amount of split parts: %i \n", length);
}
void TASK_5() {
	char* input = get_input(200, "Enter numbers separated with space.");
	char** splitinput = string_split(input, " ");
	int arraylength = array_length(splitinput);
 
	int counter = 0;
 
    for (int i = 0; i < arraylength; i++) {
        int num = chartoint(splitinput[i]);
        if (num % 2 == 0) {
            counter += 1;
        }
    }
 
	printf("Amount of even numbers: %i \n", counter);	
}
void TASK_6() {

    char* amountinput = get_input(1, "Amount of lines?");
    int amount = chartoint(amountinput) ;

    char** lines = new char*[amount];
    int* lengths = new int[amount];

	printf("Enter %i lines.", amount);

    for (int i = 0; i < amount; i++) {
        char* input = get_input(200, "");
        lines[i] = input;
        lengths[i] = string_len(input);
        //-- prints c os y not
        const int amountleft = amount - i - 1;
        if (amountleft > 0) {
            printf("%i lines left.", amountleft);
        }
    }

    for (int i = 0; i < amount - 1; i++) {
        for (int j = 0; j < amount - i - 1; j++) {
            if (lengths[j] > lengths[j + 1]) {
                int temporarylength = lengths[j];
                lengths[j] = lengths[j + 1];
                lengths[j + 1] = temporarylength;
                char* temporaryline = lines[j];
                lines[j] = lines[j + 1];
                lines[j + 1] = temporaryline;
            }
        }
    }

    //-- printing out the sorted lines

    printf("sorted from lowest to longest\n\n");

    for (int i = 0; i < amount; i++) {
        printf("%s\n", lines[i]);
    }

    printf("\n");

}
void TASK_7() {

    char* amountinput = get_input(1, "Amount of lines?");
    char* longerthan = get_input(1, "Longer than how many characters?");
    int amount = chartoint(amountinput) ;
    int actualamount = 0;
    char** lines = new char*[amount];

	printf("Enter %i lines.", amount);

    for (int i = 0; i < amount; i++) {
        char* input = get_input(200, "");

        if (string_len(input) > chartoint(longerthan)) {
            lines[actualamount] = input;
            actualamount += 1;
        }

        const int amountleft = amount - i - 1;

        if (amountleft > 0) {
            printf("%i lines left.", amountleft);
        }

    }

    //-- printing out the lines

    printf("Lines longer than %s characters:\n\n", longerthan);

    for (int i = 0; i < actualamount; i++) {
        printf("%s\n", lines[i]);
    }

    printf("\n");

}
void TASK_8() {
    const char* correctpassword = "password777";
    int amountofattempts = 3;

    printf("Your password: %s \n\n", correctpassword);

    bool accessgranted = false;

    while ( !accessgranted ) {
        char* input = get_input(200, "Enter password.");
        if (string_equals(input, correctpassword)) {
            printf("Correct password.\n");
            accessgranted = true;
        } else {
            if (amountofattempts-1 <= 0) {
                printf("Wrong password, no attempts left.\nAccess denied. \n\n");
                return;
            } else {
                amountofattempts -= 1;
                printf("Wrong password, attempts left: %i.\n\n", amountofattempts);
            }
        }

    }

    printf("Access granted. \n\n");

}
void TASK_9() {
    const char* correctpassword = "password777";
    int amountofattempts = 3;

    printf("Your password: %s \n\n", correctpassword);

    bool accessgranted = false;

    while ( !accessgranted ) {
        char* input = get_input(200, "Enter password.");
        if (string_equals(input, correctpassword)) {
            printf("Correct password.\n\n");
            accessgranted = true;
        } else {
            if (amountofattempts-1 <= 0) {
                printf("Wrong password, no attempts left.\nAccess denied. \n\n");
                return;
            } else {
                amountofattempts -= 1;
                printf("Wrong password, attempts left: %i.\n\n", amountofattempts);
            }
        }

    }

    printf("Access granted. \n\n");

    //-- configs

    const int MaxWithdrawalAmount = 20000;

    //-- balanc

    int Balance = 50000;
    int WithdrawnAmount = 0;

    auto PrintUserInformation = [&]() {
        printf("Current balance: $%i. \n", Balance);
        printf("Withdrawn amount: $%i. \n", WithdrawnAmount);
        printf("Available money for withdrawal left: $%i. \n", MaxWithdrawalAmount - WithdrawnAmount);
        printf("\n");
    };

    auto PrintConfigurations = [&]() {
        printf("Max withdrawal amount per day: $%i. \n", MaxWithdrawalAmount);
        printf("\n");
    };

    auto PrintOptions = [&]() {
        printf("Options: \n");
        printf("1. Withdraw money. \n");
        printf("2. Deposit money. \n");
        printf("3. Show information. \n");
        printf("4. Exit. \n");
        printf("\n");
    };

    bool Finished = false;

    PrintConfigurations();

    while (Finished != true) {

        PrintUserInformation();
        PrintOptions();

        char* input = get_input(1, "Enter option number.");
        int option = chartoint(input);

        switch (option) {
            case 1: {
                char* amountinput = get_input(1, "Enter amount to withdraw.");
                int amount = chartoint(amountinput);
                if (amount > Balance) {
                    printf("Not enough balance. \n\n");
                } else if (WithdrawnAmount + amount > MaxWithdrawalAmount) {
                    printf("Withdrawal limit exceeded. \n\n");
                } else {
                    Balance -= amount;
                    WithdrawnAmount += amount;
                    printf("Successfully withdrawn $%i. \n\n", amount);
                }
                break;
            }
            case 2: {
                char* amountinput = get_input(1, "Enter amount to deposit.");
                int amount = chartoint(amountinput);
                Balance += amount;
                printf("Successfully deposited $%i. \n\n", amount);
                break;
            }
            case 3: {

                PrintConfigurations();

                break;
            }
            case 4: {
                Finished = true;
                printf("Goodbye! \n\n");
                break;
            }
            default: {
                printf("Invalid option. \n\n");
                break;
            }
        }

    }

}
void TASK_10() {

    const int MaxSpots = 10;
    int OccupiedSpots = 0;

    char** ParkedPlates = new char*[MaxSpots];
    int* SpotNumbers = new int[MaxSpots];
    for (int i = 0; i < MaxSpots; i++) {
        ParkedPlates[i] = nullptr;
        SpotNumbers[i] = 0;
    }

    auto FindPlate = [&](const char* plate) -> int {
        for (int i = 0; i < MaxSpots; i++) {
            if (ParkedPlates[i] != nullptr && string_equals(ParkedPlates[i], plate)) {
                return i;
            }
        }
        return -1;
    };

    auto FindFreeSpot = [&]() -> int {
        for (int i = 0; i < MaxSpots; i++) {
            if (ParkedPlates[i] == nullptr) return i;
        }
        return -1;
    };

    auto PrintStatus = [&]() {
        printf("Parking status: %i/%i spots occupied.\n", OccupiedSpots, MaxSpots);
        if (OccupiedSpots > 0) {
            printf("Parked vehicles:\n");
            for (int i = 0; i < MaxSpots; i++) {
                if (ParkedPlates[i] != nullptr) {
                    printf("  Spot %i: %s\n", SpotNumbers[i], ParkedPlates[i]);
                }
            }
        }
        printf("\n");
    };

    auto PrintOptions = [&]() {
        printf("Options:\n");
        printf("1. Enter parking (in).\n");
        printf("2. Leave parking (out).\n");
        printf("3. Show status.\n");
        printf("4. Exit.\n");
        printf("\n");
    };

    printf("=== Parking simulation ===\n");
    printf("Total spots: %i\n\n", MaxSpots);

    bool Finished = false;

    while (!Finished) {

        PrintStatus();
        PrintOptions();

        char* input = get_input(1, "Enter option number.");
        int option = chartoint(input);

        switch (option) {

            case 1: {
                if (OccupiedSpots >= MaxSpots) {
                    printf("Parking is full. No spots available.\n\n");
                    break;
                }
                char* plate = get_input(10, "Enter vehicle plate number.");
                if (FindPlate(plate) != -1) {
                    printf("Vehicle %s is already parked.\n\n", plate);
                    break;
                }
                int slot = FindFreeSpot();
                ParkedPlates[slot] = plate;
                SpotNumbers[slot] = slot + 1;
                OccupiedSpots += 1;
                printf("Vehicle %s parked at spot %i.\n\n", plate, slot + 1);
                break;
            }

            case 2: {
                if (OccupiedSpots == 0) {
                    printf("Parking is empty.\n\n");
                    break;
                }
                char* plate = get_input(10, "Enter vehicle plate number.");
                int slot = FindPlate(plate);
                if (slot == -1) {
                    printf("Vehicle %s not found in parking.\n\n", plate);
                    break;
                }
                printf("Vehicle %s has left spot %i.\n\n", plate, SpotNumbers[slot]);
                ParkedPlates[slot] = nullptr;
                SpotNumbers[slot] = 0;
                OccupiedSpots -= 1;
                break;
            }

            case 3: {
                
                break;
            }

            case 4: {
                Finished = true;
                printf("Closing parking. Goodbye!\n\n");
                break;
            }

            default: {
                printf("Invalid option.\n\n");
                break;
            }
        }
    }
}
 
int main() {
	//-- tasks validation stuff
 
	printline();
	printf("List of available tasks: \n");
	printline();
 
	int TaskToCheck = FirstTask;
 
    int total_tasks = sizeof(TasksIndex) / sizeof(TasksIndex[0]);
 
    for (int i = 0; i < total_tasks; i++) {
        if (TasksIndex[i] != nullptr) {
            printf("TASK_%d \n", FirstTask + i);
        }
    }
 
	printline();
	printf("\n");
 
    bool received = false;
 
    while(received == false) {
    	char* input = get_input(1, "Enter task number.");
    	int task_number = chartoint(input) - FirstTask;
    	if( TasksIndex[task_number] != nullptr ){
    		received = true;
    		printline();
    		printf("\n");
			TasksIndex[task_number]();
    		printline();
    		printf("\n");
		} else {
			printf("Task ''%s'' doesn't exist. \n", input);
		}
	}
 
    return 0;
}
