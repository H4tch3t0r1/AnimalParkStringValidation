#include <iostream>
#include <string>
#include <vector>
using namespace std;

//Validity helpers - These refer to the rules given

bool checkLength(string s){ //RULE 1 - Strings with one or less character are invalid
    int size = s.size(); //check the size of the given string
    if (size<=1) return false; 
    else{
        return true;
    }
}
bool checkFirst(string s){ //RULE 2 - First character must be an animal character
    char first = s[0];
    return first == 'c' || first == 'C' || first == 'd' || first == 'D'; //First character must be one of these four
}
bool illegalCharacters(string s){ //RULE 3 - No illegal characters
    string legal = "cCdDpP-+"; //All of the legal characters
    for (char c : s) { //check through string s for legal characters
        if (legal.find(c) == string::npos) return false; //if an illegal character is found (not matching on of the characters in string legal)
    }
    return true;
}
bool checkLastChar(string s){ //RULE 4 - Last character must be a 'P' or a 'p'
    char last = s[s.size()-1]; //finds the last character of string s
    return  last == 'p'  ||  last == 'P'; //you can directly return statements in bools
}
bool noMixedPets(string s){ //RULE 5 - No pet characters can be adjacent to each other
    string noMix[] = { //Create an array to hold all of the substrings we're testing for
        "cc", "cC", "cD", "cd",
        "Cc", "CC", "CD", "Cd",
        "Dc", "DC", "DD", "Dd",
        "dc", "dC", "dD", "dd"
    };
    for (const string& combo:noMix){
        if (s.find(combo) != string::npos) return false; //if a combination is found (matching one of the substrings of noMix)
    }
    return true;
}
bool noPeopleBeforePets(string s){ //RULE 6 - No people characters before pets
    string noPeepsBP[] = { //Create an array again for all of the illegal combinations
        "Pc", "PC", "PD", "Pd",
        "pc", "pC", "pD", "pd"
    };
    for (const string& combo:noPeepsBP){
        if (s.find(combo) != string::npos) return false; //test for the combinations in the array
    }
    return true;
}
bool noPeopleLeavingWithoutPet(string s){ //RULE 7 - No person leaving w/o a pet
    string noPeepsLWOP[] = { 
        "-P", "-p"
    };
    for (const string& combo:noPeepsLWOP){
        if (s.find(combo) != string::npos) return false; //test for the two combinations
    }
    return true;
}
bool noPeopleEnteringWithoutPet(string s){ //RULE 8 - No person entering w/o a pet
    string noPeepsEWOP[] = { 
        "+P", "+p"
    };
    for (const string& combo:noPeepsEWOP){
        if (s.find(combo) != string::npos) return false; //test for the two combinations
    }
    return true;
}

//Counting - Entered

int countKittens(string s){
    int countKit = 0;
    for (char c : s){
        if (c=='-') break;
        if (c=='c') countKit++;
    }
    return countKit;
}
int countCats(string s){
    int countCat = 0;
    for (char c : s){
        if (c=='-') break;
        if (c=='C') countCat++;
    }
    return countCat;
}
int countPuppies(string s){
    int countPup = 0;
    for (char c : s){
        if (c=='-') break;
        if (c=='d') countPup++;
    }
    return countPup;
}
int countDogs(string s){
    int countDog = 0;
    for (char c : s){
        if (c=='-') break;
        if (c=='D') countDog++;
    }
    return countDog;
}
int countChildren(string s){
    int countChild = 0;
    for (char c : s){
        if (c=='-') break;
        if (c=='p') countChild++;
    }
    return countChild;
}
int countAdults(string s){
    int countAd = 0;
    for (char c : s){
        if (c=='-') break;
        if (c=='P') countAd++;
    }
    return countAd;
}

//Counting - Leaving

int countKittensLeaving(string s){
    int countKitL = 0;
    bool inside = false;
    for (char c : s) {
        if (c == '-') inside = true;
        else if (c == '+') inside = false;
        else if (inside && c == 'c') countKitL++;
    }
    return countKitL;
}
int countCatsLeaving(string s){
    int countCatL = 0;
    bool inside = false;
    for (char c : s) {
        if (c == '-') inside = true;
        else if (c == '+') inside = false;
        else if (inside && c == 'C') countCatL++;
    }
    return countCatL;
}
int countPuppiesLeaving(string s){
    int countPupL = 0;
    bool inside = false;
    for (char c : s) {
        if (c == '-') inside = true;
        else if (c == '+') inside = false;
        else if (inside && c == 'd') countPupL++;
    }
    return countPupL;
}
int countDogsLeaving(string s){
    int countDogL = 0;
    bool inside = false;
    for (char c : s) {
        if (c == '-') inside = true;
        else if (c == '+') inside = false;
        else if (inside && c == 'D') countDogL++;
    }
    return countDogL;
}
int countChildrenLeaving(string s){
    int countChildL = 0;
    bool inside = false;
    for (char c : s) {
        if (c == '-') inside = true;
        else if (c == '+') inside = false;
        else if (inside && c == 'p') countChildL++;
    }
    return countChildL;
}
int countAdultsLeaving(string s){
   int countAdL = 0;
    bool inside = false;
    for (char c : s) {
        if (c == '-') inside = true;
        else if (c == '+') inside = false;
        else if (inside && c == 'P') countAdL++;
    }
    return countAdL;
}

//Checks for impossible counts

int  catsLeft(string s){
    int x = countKittens(s) + countCats(s); //Add total cats that entered
    int y = countKittensLeaving(s) + countCatsLeaving(s); //Add total cats that left
    int z = x - y; //Find out how many are still there
    if (z<0) return -1;
    else return z;
} 
int  dogsLeft(string s){
    int x = countPuppies(s) + countDogs(s);
    int y = countPuppiesLeaving(s) + countDogsLeaving(s);
    int z = x - y;
    if (z<0) return -1;
    else return z;
}  
int  peopleLeft(string s){
    int x = countChildren(s) + countAdults(s); 
    int y = countChildrenLeaving(s) + countAdultsLeaving(s); 
    int z = x - y; 
    if (z<0) return -1;
    else return z;
} 

bool checkLeft(string s){
    return catsLeft(s)>=0 && dogsLeft(s)>=0 && peopleLeft(s)>=0;
}

bool isValidAnimalParkString(string s) {
    return checkLength(s)
        && checkLastChar(s)
        && noMixedPets(s)
        && noPeopleBeforePets(s)
        && noPeopleLeavingWithoutPet(s)
        && noPeopleEnteringWithoutPet(s)
        && illegalCharacters(s)
        && checkFirst(s);
}

int main(){ //Test any amount of strings
    vector<string> S = {"CP+dp-CP-dp","abcdefg000","Cp+dp","67"};
        for(const auto & str : S){
            string teststring = str; 
            cout<<"String "<<teststring<<"\nis ";
            if (isValidAnimalParkString(teststring) && checkLeft(teststring)) cout<<"Valid \t\t";
            else{
                cout<<"Invalid \t";
            }
            cout<<"Cats Left: "<<catsLeft(teststring)<<"\t";
            cout<<"Dogs Left: "<<dogsLeft(teststring)<<"\t";
            cout<<"People Left: "<<peopleLeft(teststring)<<"\n\n";
        }
    return 0;
}