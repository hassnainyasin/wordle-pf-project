#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX_WORDS = 15000;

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
    char choice;
    cout << "Mode? (R = random, T = test mode): ";
    cin >> choice;

    if (choice == 't' || choice == 'T')
    {
        string testWord;
        bool ok = false;

        while (!ok)
        {
            cout << "Enter the answer word: ";
            cin >> testWord;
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
