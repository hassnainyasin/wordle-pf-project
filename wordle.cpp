#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX_WORDS = 15000;
const int STAT_SIZE = 10;

int loadWords(string fileName, string words[])
{
    ifstream file(fileName);

    if (!file)
    {
        cout << "Error: could not open " << fileName << endl;
        return -1;
    }

    string line;
    int lineNumber = 0;
    int count = 0;
    while (getline(file, line))
    {
        lineNumber++;

        if (line.length() > 0 && line[line.length() - 1] == '\r')
        {
            line = line.substr(0, line.length() - 1);
        }

        int n = line.length();
        bool valid = (n == 5);

        for (int i = 0; i < n; i++)
        {
            bool isSmall = (line[i] >= 'a' && line[i] <= 'z');
            bool isCapital = (line[i] >= 'A' && line[i] <= 'Z');

            if (isSmall)
            {
                line[i] = line[i] - 32;
            }
            else if (!isCapital)
            {
                valid = false;
            }
        }

        if (valid)
        {
            if (count < MAX_WORDS)
            {
                words[count] = line;
                count++;
            }
        }
        else
        {
            cout << "Warning: line " << lineNumber << " skipped (\"" << line << "\" is not a 5-letter word)" << endl;
        }
    }

    file.close();
    return count;
}

void sortWords(string words[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int minIndex = i;

        for (int j = i + 1; j < n; j++)
        {
            if (words[j] < words[minIndex])
            {
                minIndex = j;
            }
        }

        string temp = words[i];
        words[i] = words[minIndex];
        words[minIndex] = temp;
    }
}

bool isValidWord(string words[], int n, string target)
{
    int first = 0;
    int last = n - 1;

    while (first <= last)
    {
        int middle = (first + last) / 2;

        if (words[middle] == target)
        {
            return true;
        }
        else if (words[middle] < target)
        {
            first = middle + 1;
        }
        else
        {
            last = middle - 1;
        }
    }

    return false;
}
string toUpperWord(string s)
{
    int n = s.length();

    for (int i = 0; i < n; i++)
    {
        if (s[i] >= 'a' && s[i] <= 'z')
        {
            s[i] = s[i] - 32;
        }
    }

    return s;
}

string pickRandomWord(string words[], int n)
{
    int position = rand() % n;
    return words[position];
}

string chooseAnswer(string words[], int n)
{
    string choice;
    cout << "Mode? (R = random, T = test mode): ";
    cin >> choice;

    if (!cin)
    {
        return "";
    }

    choice = toUpperWord(choice);

    if (choice == "T" || choice == "TEST")
    {
        string testWord;
        bool ok = false;

        while (!ok)
        {
            cout << "Enter the answer word: ";
            cin >> testWord;

            if (!cin)
            {
                return "";
            }

            testWord = toUpperWord(testWord);

            if (testWord.length() == 5 && isValidWord(words, n, testWord))
            {
                ok = true;
            }
            else
            {
                cout << "Not in the word list. Try again." << endl;
            }
        }

        return testWord;
    }

    return pickRandomWord(words, n);
}
bool allLetters(string s) {
    int n = s.length();
    for (int i = 0; i < n; i++) {
        bool isSmall= (s[i] >= 'a' && s[i] <= 'z');
        bool isCapital=(s[i] >= 'A' && s[i] <= 'Z');
        if (!isSmall && !isCapital) {
            return false;
        }
    }
    return true;
}

string getGuess(string words[],int n)
{
    string guess;
    bool ok = false;
    while (!ok) {
        cout<<"enter a guess: ";
        cin>>guess;
        guess =toUpperWord(guess);
        if (guess.length()!=5) {
            cout<<"your guess is must five letters word:";
        }
        else if (!allLetters(guess)) {
            cout<<"your guess is must contain letters";

        }
        else if (!isValidWord(words,n, guess)){
            cout<<"your guess is not in the word list"<<endl;
        }
        else {
            ok = true;
        }
    }
    return guess;
}

string getFeedback(string answer,string guess) {
    string feedback="-----";
    bool used[5];
    for (int i = 0; i < 5; i++) {
        used[i] = false;
    }
    for (int i = 0; i < 5; i++) {
        if (answer[i] == guess[i]) {
            feedback[i]= 'G';
            used[i] = true;
        }
    }
    int counts[26];
    for (int i = 0; i < 26; i++) {
        counts[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        if (!used[i]) {
            counts[answer[i]-'A']++;
        }
    }
    for (int i = 0; i < 5; i++) {
        if (feedback[i]!='G') {
            int slot = guess[i]-'A';
            if (counts[slot]>0) {
                feedback[i]='Y';
                counts[slot]--;
            }
        }
    }
return feedback;
}
int playGame(string words[], int count, bool hardMode)
{
    string answer = chooseAnswer(words, count);

    string guesses[6];
    string feedbacks[6];

    int turn = 0;
    bool won = false;

    while (turn < 6 && !won)
    {
        string guess = getGuess(words, count);

        guesses[turn] = guess;
        feedbacks[turn] = getFeedback(answer, guess);
        turn++;

        cout << endl;
        for (int i = 0; i < turn; i++)
        {
            cout << guesses[i] << "  " << feedbacks[i] << endl;
        }
        cout << endl;

        if (guess == answer)
        {
            won = true;
        }
    }

    if (won)
    {
        if (turn == 1)
        {
            cout << "You win! You guessed it in 1 guess." << endl;
        }
        else
        {
            cout << "You win! You guessed it in " << turn << " guesses." << endl;
        }
        return turn;
    }

    cout << "Game over. The answer was " << answer << "." << endl;
    return 0;
}
void updateKeyboard(char keyboard[], string guess, string feedback)
{
    for (int i = 0; i < 5; i++)
    {
        int slot = guess[i] - 'A';

        if (feedback[i] == 'G')
        {
            keyboard[slot] = 'G';
        }
        else if (feedback[i] == 'Y' && keyboard[slot] != 'G')
        {
            keyboard[slot] = 'Y';
        }
        else if (feedback[i] == '-' && keyboard[slot] == ' ')
        {
            keyboard[slot] = '-';
        }
    }
}

void showKeyboard(char keyboard[])
{
    string rows[3] = {"QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"};

    for (int r = 0; r < 3; r++)
    {
        for (int i = 0; i < (int)rows[r].length(); i++)
        {
            char letter = rows[r][i];
            char state = keyboard[letter - 'A'];

            if (state == ' ')
            {
                cout << letter << "  ";
            }
            else
            {
                cout << letter << state << " ";
            }
        }
        cout << endl;
    }
}
void loadStats(int stats[])
{
    for (int i = 0; i < STAT_SIZE; i++)
    {
        stats[i] = 0;
    }

    ifstream file("stats.txt");

    if (!file)
    {
        return;
    }

    int temp[STAT_SIZE];

    for (int i = 0; i < STAT_SIZE; i++)
    {
        if (!(file >> temp[i]) || temp[i] < 0)
        {
            cout << "Warning: stats.txt is damaged. Starting fresh." << endl;
            return;
        }
    }

    for (int i = 0; i < STAT_SIZE; i++)
    {
        stats[i] = temp[i];
    }
}

void saveStats(int stats[])
{
    ofstream file("stats.txt");

    for (int i = 0; i < STAT_SIZE; i++)
    {
        file << stats[i] << endl;
    }
}

void recordResult(int stats[], int result)
{
    stats[0]++;

    if (result > 0)
    {
        stats[1]++;
        stats[2]++;

        if (stats[2] > stats[3])
        {
            stats[3] = stats[2];
        }

        stats[3 + result]++;
    }
    else
    {
        stats[2] = 0;
    }
}
void showStats(int stats[])
{
    cout << endl;
    cout << "===== STATISTICS =====" << endl;

    if (stats[0] == 0)
    {
        cout << "No games played yet." << endl;
        return;
    }

    cout << "Games played:   " << stats[0] << endl;
    cout << "Win rate:       " << stats[1] * 100 / stats[0] << "%" << endl;
    cout << "Current streak: " << stats[2] << endl;
    cout << "Best streak:    " << stats[3] << endl;
    cout << "Wins by number of guesses:" << endl;

    for (int g = 1; g <= 6; g++)
    {
        cout << g << ": " << stats[3 + g] << endl;
    }
}


const int STATS_SIZE = 10;

void resetStats(int stats[])
{
    for (int i = 0; i < STATS_SIZE; i++)
    {
        stats[i] = 0;
    }
}

void loadStats(string fileName, int stats[])
{
    ifstream file(fileName);

    if (!file)
    {
        resetStats(stats);
        return;
    }

    bool ok = true;

    for (int i = 0; i < STATS_SIZE; i++)
    {
        if (!(file >> stats[i]) || stats[i] < 0)
        {
            ok = false;
        }
    }

    if (ok)
    {
        int distTotal = 0;
        for (int i = 4; i < STATS_SIZE; i++)
        {
            distTotal = distTotal + stats[i];
        }

        if (stats[1] > stats[0] || distTotal != stats[1] || stats[2] > stats[3])
        {
            ok = false;
        }
    }

    if (!ok)
    {
        cout << "Warning: " << fileName << " is empty or damaged. Starting statistics from zero." << endl;
        resetStats(stats);
    }

    file.close();
}

void saveStats(string fileName, int stats[])
{
    ofstream file(fileName);

    if (!file)
    {
        cout << "Warning: could not save " << fileName << endl;
        return;
    }

    for (int i = 0; i < STATS_SIZE; i++)
    {
        file << stats[i] << " ";
    }
    file << endl;

    file.close();
}


void updateStats(int stats[], int result)
{
    stats[0]++;

    if (result > 0)
    {
        stats[1]++;
        stats[2]++;

        if (stats[2] > stats[3])
        {
            stats[3] = stats[2];
        }

        stats[3 + result]++;
    }
    else
    {
        stats[2] = 0;
    }
}

void showStats(int stats[])
{
    int percent = 0;

    if (stats[0] > 0)
    {
        percent = (stats[1] * 100 + stats[0] / 2) / stats[0];
    }

    cout << endl;
    cout << "===== STATISTICS =====" << endl;
    cout << "Games played   : " << stats[0] << endl;
    cout << "Win percentage : " << percent << "%" << endl;
    cout << "Current streak : " << stats[2] << endl;
    cout << "Best streak    : " << stats[3] << endl;
    cout << "Guess distribution (wins):" << endl;

    for (int i = 1; i <= 6; i++)
    {
        cout << i << " | ";

        for (int j = 0; j < stats[3 + i]; j++)
        {
            cout << "*";
        }

        cout << " (" << stats[3 + i] << ")" << endl;
    }
}


void recordGame(int stats[], int result)
{
    updateStats(stats, result);
    saveStats("stats.txt", stats);
    showStats(stats);
}



bool checkHardMode(string guess, string guesses[], string feedbacks[], int turns, string& message)
{
    for (int t = 0; t < turns; t++)
    {
        for (int i = 0; i < 5; i++)
        {
            char letter = guesses[t][i];

            if (feedbacks[t][i] == 'G')
            {
                if (guess[i] != letter)
                {
                    message = string("Hard mode: position ") + char('1' + i) + " must be " + letter + ".";
                    return false;
                }
            }
            else if (feedbacks[t][i] == 'Y')
            {
                bool found = false;

                for (int j = 0; j < 5; j++)
                {
                    if (guess[j] == letter)
                    {
                        found = true;
                    }
                }

                if (!found)
                {
                    message = string("Hard mode: your guess must contain the letter ") + letter + ".";
                    return false;
                }
            }
        }
    }

    return true;
}

string checkHardMode(string guess, string guesses[], string feedbacks[], int turns)
{
    for (int t = 0; t < turns; t++)
    {
        for (int i = 0; i < 5; i++)
        {
            char letter = guesses[t][i];

            if (feedbacks[t][i] == 'G' && guess[i] != letter)
            {
                return string("Hard mode: position ") + to_string(i + 1) + " must be " + letter + ".";
            }
            if (feedbacks[t][i] == 'Y' && guess.find(letter) == string::npos)
            {
                return string("Hard mode: your guess must contain ") + letter + ".";
            }
        }
    }
    return "";
}
bool matchesHistory(string word, string guesses[], string feedbacks[], int turns)
{
    for (int t = 0; t < turns; t++)
    {
        if (getFeedback(word, guesses[t]) != feedbacks[t])
        {
            return false;
        }
    }
    return true;
}

void showHint(string words[], int n, string guesses[], string feedbacks[], int turns)
{
    int candidates = 0;
    int freq[26];

    for (int i = 0; i < 26; i++)
    {
        freq[i] = 0;
    }

    for (int w = 0; w < n; w++)
    {
        if (matchesHistory(words[w], guesses, feedbacks, turns))
        {
            candidates++;
            for (int i = 0; i < 5; i++)
            {
                freq[words[w][i] - 'A']++;
            }
        }
    }

    if (candidates == 0)
    {
        cout << "No word matches your guesses so far." << endl;
        return;
    }

    cout << "Possible answers (" << candidates << "):";

    int shown = 0;
    string best = "";
    int bestScore = -1;

    for (int w = 0; w < n; w++)
    {
        if (matchesHistory(words[w], guesses, feedbacks, turns))
        {
            if (shown < 20)
            {
                cout << " " << words[w];
                shown++;
            }

            int score = 0;
            for (int i = 0; i < 5; i++)
            {
                score += freq[words[w][i] - 'A'];
            }

            if (score > bestScore)
            {
                bestScore = score;
                best = words[w];
            }
        }
    }

    if (candidates > shown)
    {
        cout << " ... and more";
    }
    cout << endl;
    cout << "Suggested guess: " << best << endl;
}
int main()
{
    srand(time(0));

    string words[MAX_WORDS];
    int count = loadWords("words.txt", words);

    if (count == -1)
    {
        return 1;
    }
    if (count == 0)
    {
        cout << "Error: no valid words were loaded." << endl;
        return 1;
    }

    sortWords(words, count);

    int stats[STAT_SIZE];
    loadStats(stats);

    bool running = true;

    while (running)
    {
        cout << endl;
        cout << "===== WORDLE MENU =====" << endl;
        cout << "1. play" << endl;
        cout << "2. hard mode" << endl;
        cout << "3. statistics" << endl;
        cout << "4. quit" << endl;
        cout << "Choose (type the word or the number): ";

        string choice;
        cin >> choice;

        if (!cin)
        {
            running = false;
        }
        else
        {
            choice = toUpperWord(choice);

            if (choice == "PLAY" || choice == "1" || choice == "HARD" || choice == "2")
            {
                bool hard = (choice == "HARD" || choice == "2");
                int result = playGame(words, count, hard);

                if (result == -1)
                {
                    running = false;
                }
                else
                {
                    recordResult(stats, result);
                    saveStats(stats);
                }
            }
            else if (choice == "STATISTICS" || choice == "STATS" || choice == "3")
            {
                showStats(stats);
            }
            else if (choice == "QUIT" || choice == "4")
            {
                running = false;
            }
            else
            {
                cout << "Invalid choice. Please try again." << endl;
            }
        }
    }

    cout << "Goodbye!" << endl;
    return 0;
}