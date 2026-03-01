#include <iostream>
#include <vector>
#include <cassert>
using namespace std; 

enum Length{
    LONG,
    SHORT,
    UNKOWN
};

using Foot = std::vector<Length>;

const Foot SPONDEE = { Length::LONG, Length::LONG                 };
const Foot TROCHEE = { Length::LONG, Length::SHORT                };
const Foot DACTYL  = { Length::LONG, Length::SHORT, Length::SHORT };

const vector<vector<Foot>>  DACTYLIC_HEXAMETER = {{SPONDEE, DACTYL}, {SPONDEE, DACTYL}, {SPONDEE, DACTYL}, {SPONDEE, DACTYL}, {SPONDEE, DACTYL}, {SPONDEE, TROCHEE}};


int getNumberOfVowelsInCurrentLine(vector<Foot> currentVector){
    int output = 0;
    for(Foot ft : currentVector){
        for (Length l : ft){
            output++;
        }
    }
    return output;

}
// Check if a line lines up with the current knowedge
bool lineAlinesWithKnownLenghts(vector<Length> knownLengths, vector<Foot> currentLine){
    int lenghtIndex = 0;

    for(int i = 0; i < currentLine.size(); i++){
        for (Length l : currentLine[i]){
            if((knownLengths[lenghtIndex] != l) && (knownLengths[lenghtIndex] != Length::UNKOWN)){
                return false;
            }
            lenghtIndex++;
        }
    }
    return true; 
}
vector<vector<Foot> > getAllPossible(vector<vector<Foot>> possibleMeter, vector<Length> knownLengths, vector<Foot> currentLine = {}, int footIndex = 0){
    int currentVowelCount = getNumberOfVowelsInCurrentLine(currentLine);
    int totalVowelCount = knownLengths.size();

    if ((currentVowelCount == totalVowelCount) xor (currentLine.size() == possibleMeter.size())){
        return {}; // Returns an empty vector to show that this branch fails 
    }
    if ((currentVowelCount > totalVowelCount) || (currentLine.size() > possibleMeter.size())){
        return {}; // Returns an empty vector to show that this branch fails 
    }
    if ((currentVowelCount == totalVowelCount) && (currentLine.size() == possibleMeter.size())){
        if (lineAlinesWithKnownLenghts(knownLengths, currentLine)){
            return {currentLine}; // This branch has successfully made it to the end and aligns with the info that aligns with the known lenghts
        }else {
            return {};
        }
    }

    vector<Foot> possibleNextFeet = possibleMeter[footIndex];
    vector<vector<Foot> > validChildren; 
    for(Foot nextFoot : possibleNextFeet){
        vector<Foot> lineWithNextFoot = currentLine;
        lineWithNextFoot.push_back(nextFoot); 
        
        vector<vector<Foot> > childrenOfNextFoot = getAllPossible(possibleMeter, knownLengths, lineWithNextFoot, footIndex + 1);

        for (vector<Foot> path : childrenOfNextFoot) {
            if (path.size() != 0)
                validChildren.push_back(path);
        }
    }
    return validChildren;
}

void displayMeter(vector<Foot> meter){
    int index = 0;
    for(Foot ft : meter){
        for (Length l: ft){
            if (l == Length::LONG){
                cout <<  "-";
            }else if (l == Length::SHORT){
                cout << "u";
            }
        }
        if (index < meter.size()-1){
            cout << "|"; 

        }
        index++;
    }
    cout << endl; 
}
void displayAllPossibleMeter(vector<vector<Foot> > allPossibleMeters){
    for(vector<Foot> meter : allPossibleMeters){
        displayMeter(meter);
    }

}
vector<Length> stringToLength(string input){
    vector<Length> output; 
    for(char c : input){
        if (c == '-'){
            output.push_back(Length::LONG);
        }else if (c == 'u'){
            output.push_back(Length::SHORT);
        }else if (c == 'x'){
            output.push_back(Length::UNKOWN);
        }
    }
    return output; 
}

void replaceString(std::string& text,
                   const std::string& target,
                   const std::string& replacement)
{
    if (target.empty()) return;  // safety guard

    size_t pos = 0;

    while ((pos = text.find(target, pos)) != std::string::npos)
    {
        text.replace(pos, target.length(), replacement);
        pos += replacement.length();  
    }
}

const string DIPTHONG_SYMBOL = "@";
const string DIGRAPH_SYMBOL  = "?";
const string SHORT_VOWEL     = "$";

// If something is wrong there is probably an error with this list
string replaceDipthongsAndDigraph(string input){
    string output = input; 
    vector<string> digraphs   = {"qu", "ch", "th", "ph"};
    vector<string> dipthongs  = {"au", "ae", "oe", "ui", "eu", "ei", "oi"};

    replaceString(output,"que", DIGRAPH_SYMBOL + SHORT_VOWEL); // marks que as a short vowel

    for (string digraph : digraphs){
        replaceString(output,digraph, DIGRAPH_SYMBOL);
    }
    for (string dipthong : dipthongs){
        replaceString(output,dipthong, DIPTHONG_SYMBOL);
    }
    return output; 
}
int main(){
    string input = "arma virumque cano troiae qui primus ab oris"; 
    cout << replaceDipthongsAndDigraph(input) << endl;
    // Counted 15 vowels automate this later

    // vector<Length> inputedKnownLengths =  stringToLength("-xx-uxx---xxxxx");
    // displayAllPossibleMeter(getAllPossible(DACTYLIC_HEXAMETER, inputedKnownLengths));

    return 0; 
}
/* First Successful Test with 15 vowels and all unknowns
--|--|-uu|-uu|-uu|--
--|--|-uu|-uu|-uu|-u
--|-uu|--|-uu|-uu|--
--|-uu|--|-uu|-uu|-u
--|-uu|-uu|--|-uu|--
--|-uu|-uu|--|-uu|-u
--|-uu|-uu|-uu|--|--
--|-uu|-uu|-uu|--|-u
-uu|--|--|-uu|-uu|--
-uu|--|--|-uu|-uu|-u
-uu|--|-uu|--|-uu|--
-uu|--|-uu|--|-uu|-u
-uu|--|-uu|-uu|--|--
-uu|--|-uu|-uu|--|-u
-uu|-uu|--|--|-uu|--
-uu|-uu|--|--|-uu|-u
-uu|-uu|--|-uu|--|--
-uu|-uu|--|-uu|--|-u
-uu|-uu|-uu|--|--|--
-uu|-uu|-uu|--|--|-u
*/

/* First succefull Use of knowledge:
Given  "-xx-uxx---xxxxx" for "arma virumque cano troiae qui primus ab oris"

-uu|-uu|--|--|-uu|--
-uu|-uu|--|--|-uu|-u
*/