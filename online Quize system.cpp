#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <fstream>
#include <algorithm>

using namespace std;

// ================= USER LOGIN =================
bool login() {
    string username, password;

    cout << "===== Login System =====\n";
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;

    if (username == "admin" && password == "1234") {
        cout << "Login Successful!\n\n";
        return true;
    } else {
        cout << "Invalid Login!\n";
        return false;
    }
}

// ================= QUESTION STRUCT =================
struct Question {
    string questionText;
    string options[4];
    char correctAnswer;
};

// ================= RANDOM GENERATOR =================
void shuffleQuestions(vector<Question> &quiz) {
    srand(time(0));
    random_shuffle(quiz.begin(), quiz.end());
}

// ================= SAVE RESULT =================
void saveResult(string name, float score, float percentage) {
    ofstream file("results.txt", ios::app);

    if (file.is_open()) {
        file << "Name: " << name << endl;
        file << "Score: " << score << endl;
        file << "Percentage: " << percentage << "%" << endl;
        file << "----------------------\n";
        file.close();
    } else {
        cout << "Error saving file!\n";
    }
}

// ================= TEST SYSTEM =================
void startTest(vector<Question> &quiz, string username) {
    float score = 0;
    char answer;

    shuffleQuestions(quiz);

    cout << "\n===== Army MCQ Test =====\n";

    for (int i = 0; i < quiz.size(); i++) {
        cout << "\nQ" << i + 1 << ": " << quiz[i].questionText << endl;

        for (int j = 0; j < 4; j++) {
            cout << char('A' + j) << ") " << quiz[i].options[j] << endl;
        }

        cout << "Answer: ";
        cin >> answer;

        if (toupper(answer) == quiz[i].correctAnswer) {
            cout << "Correct!\n";
            score += 1;
        } else {
            cout << "Wrong! Correct: " << quiz[i].correctAnswer << endl;
            score -= 0.25;  // Negative marking
        }
    }

    float percentage = (score / quiz.size()) * 100;

    cout << "\n===== RESULT =====\n";
    cout << "Score: " << score << "/" << quiz.size() << endl;
    cout << "Percentage: " << percentage << "%\n";

    if (percentage >= 50)
        cout << "PASS\n";
    else
        cout << "FAIL\n";

    saveResult(username, score, percentage);
}

// ================= MAIN =================
int main() {
    if (!login()) return 0;

    string name;
    cout << "Enter Your Name: ";
    cin >> name;

    vector<Question> quiz = {
        {"Capital of Pakistan?", {"Karachi", "Lahore", "Islamabad", "Quetta"}, 'C'},
        {"2 + 2 = ?", {"3", "4", "5", "6"}, 'B'},
        {"Largest planet?", {"Earth", "Mars", "Jupiter", "Venus"}, 'C'},
        {"Founder of Pakistan?", {"Iqbal", "Jinnah", "Sir Syed", "Liaquat"}, 'B'},
        {"Speed of light?", {"3x10^8", "5x10^6", "9.8", "1x10^2"}, 'A'}
    };

    startTest(quiz, name);

    return 0;
}