    #include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

class Question {
public:
    string questionText;
    string optionA, optionB, optionC, optionD;
    char correctAnswer;

    void inputQuestion() {
        cin.ignore();

        cout << "\nEnter Question: ";
        getline(cin, questionText);

        cout << "Option A: ";
        getline(cin, optionA);

        cout << "Option B: ";
        getline(cin, optionB);

        cout << "Option C: ";
        getline(cin, optionC);

        cout << "Option D: ";
        getline(cin, optionD);

        cout << "Correct Answer (A/B/C/D): ";
        cin >> correctAnswer;
    }

    void displayQuestion(int index) {
        cout << "\nQuestion " << index + 1 << ": " << questionText << endl;
        cout << "A. " << optionA << endl;
        cout << "B. " << optionB << endl;
        cout << "C. " << optionC << endl;
        cout << "D. " << optionD << endl;
        cout << "Correct Answer: " << correctAnswer << endl;
    }

    void saveToFile(ofstream &file) {
        file << questionText << endl;
        file << optionA << endl;
        file << optionB << endl;
        file << optionC << endl;
        file << optionD << endl;
        file << correctAnswer << endl;
    }

    void loadFromFile(ifstream &file) {
        getline(file, questionText);
        getline(file, optionA);
        getline(file, optionB);
        getline(file, optionC);
        getline(file, optionD);
        file >> correctAnswer;
        file.ignore();
    }
};

class QuizManager {
private:
    vector<Question> questions;

public:
    void addQuestion() {
        Question q;
        q.inputQuestion();
        questions.push_back(q);

        cout << "\nQuestion Added Successfully!\n";
    }

    void displayAllQuestions() {
        if (questions.empty()) {
            cout << "\nNo Questions Available.\n";
            return;
        }

        for (int i = 0; i < questions.size(); i++) {
            questions[i].displayQuestion(i);
        }
    }

    void saveQuestions() {
        ofstream file("questions.txt");

        if (!file) {
            cout << "Error opening file!\n";
            return;
        }

        file << questions.size() << endl;

        for (auto &q : questions) {
            q.saveToFile(file);
        }

        file.close();
        cout << "\nQuestions Saved to File Successfully!\n";
    }

    void loadQuestions() {
        ifstream file("questions.txt");

        if (!file) {
            cout << "\nNo Saved File Found.\n";
            return;
        }

        int count;
        file >> count;
        file.ignore();

        questions.clear();

        for (int i = 0; i < count; i++) {
            Question q;
            q.loadFromFile(file);
            questions.push_back(q);
        }

        file.close();
        cout << "\nQuestions Loaded Successfully!\n";
    }

    void startQuiz() {
        if (questions.empty()) {
            cout << "\nNo Questions Available for Quiz.\n";
            return;
        }

        int score = 0;
        char answer;

        cout << "\n===== QUIZ STARTED =====\n";

        for (int i = 0; i < questions.size(); i++) {
            cout << "\nQ" << i + 1 << ": "
                 << questions[i].questionText << endl;

            cout << "A. " << questions[i].optionA << endl;
            cout << "B. " << questions[i].optionB << endl;
            cout << "C. " << questions[i].optionC << endl;
            cout << "D. " << questions[i].optionD << endl;

            cout << "Your Answer: ";
            cin >> answer;

            if (toupper(answer) == toupper(questions[i].correctAnswer)) {
                cout << "Correct!\n";
                score++;
            } else {
                cout << "Wrong! Correct Answer: "
                     << questions[i].correctAnswer << endl;
            }
        }

        cout << "\n===== QUIZ FINISHED =====\n";
        cout << "Your Score: " << score
             << "/" << questions.size() << endl;
    }
};

int main() {
    QuizManager manager;
    int choice;

    do {
        cout << "\n===== ONLINE QUIZ QUESTION BANK MANAGER =====\n";
        cout << "1. Add Question\n";
        cout << "2. Display Questions\n";
        cout << "3. Save Questions\n";
        cout << "4. Load Questions\n";
        cout << "5. Start Quiz\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            manager.addQuestion();
            break;

        case 2:
            manager.displayAllQuestions();
            break;

        case 3:
            manager.saveQuestions();
            break;

        case 4:
            manager.loadQuestions();
            break;

        case 5:
            manager.startQuiz();
            break;

        case 6:
            cout << "\nExiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}