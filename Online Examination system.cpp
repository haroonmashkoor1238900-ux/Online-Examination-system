#include <iostream>
#include <fstream>
#include <limits>
using namespace std;

// ================= Question Data =================
int questionId[1000];
string questionText[1000];
string optionA[1000];
string optionB[1000];
string optionC[1000];
string optionD[1000];
char correctOption[1000];
int marks[1000];

int totalQuestions = 0;

// ================= Result Data =================
string studentName[1000];
int studentRoll[1000];
int obtainedMarks[1000];
int totalMarks[1000];
float percentage[1000];
string grade[1000];

int totalResults = 0;

// ================= Function Prototypes =================
void addQuestion();
void displayQuestions();
void searchQuestion();
void updateQuestion();
void deleteQuestion();
void takeExam();
void displayResults();

void loadQuestionsFromFile();
void saveQuestionsToFile();
void loadResultsFromFile();
void saveResultsToFile();

bool validOption(char opt);
int getValidInt(string message);
char getValidChar(string message);
string calculateGrade(float pct);

string getValue(string line)
{
	int pos = line.find(":");
	string value = line.substr(pos + 1);
	value.erase(0, value.find_first_not_of(" "));
	return value;
}

int main()
{
	loadQuestionsFromFile();
	loadResultsFromFile();

	int choice = 0;
	cout << "========================================\n";
	cout << "	ONLINE EXAMINATION SYSTEM\n";
	cout << "========================================\n";

	do
	{
		cout << "\nMain Menu\n\n";
		cout << "1. Add Question\n";
		cout << "2. Display Questions\n";
		cout << "3. Search Question\n";
		cout << "4. Update Question\n";
		cout << "5. Delete Question\n";
		cout << "6. Take Exam\n";
		cout << "7. Display Results\n";
		cout << "8. Total Questions\n";
		cout << "9. Exit\n";
		cout << "========================================\n";
		cout << "Enter Your Choice: ";

		if (!(cin >> choice))
		{
			cout << "\n===================================\n";
			cout << " Invalid Input!\n";
			cout << " Please Enter Numbers Only (1-9).\n";
			cout << "===================================\n\n";

			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}

		switch (choice)
		{
		case 1:
			addQuestion();
			break;
		case 2:
			displayQuestions();
			break;
		case 3:
			searchQuestion();
			break;
		case 4:
			updateQuestion();
			break;
		case 5:
			deleteQuestion();
			break;
		case 6:
			takeExam();
			break;
		case 7:
			displayResults();
			break;
		case 8:
			cout << "\nTotal Questions : " << totalQuestions << endl;
			system("pause");
			break;
		case 9:
			cout << "========================================\n";
			cout << " Thank You For Using\n";
			cout << " Online Examination System\n";
			cout << "========================================\n";
			break;
		default:
			cout << "\nInvalid Choice!\n";
			cout << "Please Enter Between 1 and 9.\n\n";
		}

	} while (choice != 9);

	return 0;
}

// ================= Add Question =================

void addQuestion()
{
	char choice;

	do
	{
		cout << "=============================\n";
		cout << "      ADD QUESTION\n";
		cout << "=============================\n\n";

		questionId[totalQuestions] = totalQuestions + 1;

		cout << "Enter Question No " << questionId[totalQuestions] << " : ";
		cin.ignore();
		getline(cin, questionText[totalQuestions]);

		cout << "Enter Option A : ";
		getline(cin, optionA[totalQuestions]);

		cout << "Enter Option B : ";
		getline(cin, optionB[totalQuestions]);

		cout << "Enter Option C : ";
		getline(cin, optionC[totalQuestions]);

		cout << "Enter Option D : ";
		getline(cin, optionD[totalQuestions]);

		do
		{
			correctOption[totalQuestions] = getValidChar("Enter Correct Option (A/B/C/D) : ");

			if (!validOption(correctOption[totalQuestions]))
			{
				cout << "\nInvalid Option!\n";
				cout << "Please Enter A, B, C or D.\n\n";
			}
		} while (!validOption(correctOption[totalQuestions]));

		do
		{
			marks[totalQuestions] = getValidInt("Enter Marks for this Question : ");

			if (marks[totalQuestions] <= 0)
			{
				cout << "\nInvalid Marks!\n";
				cout << "Marks must be greater than 0.\n\n";
			}
		} while (marks[totalQuestions] <= 0);

		totalQuestions++;

		saveQuestionsToFile();

		cout << "\nQuestion Added Successfully.\n";
		cout << "=============================\n";

		do
		{
			cout << "Do you want to add another question? (Y/N): ";
			cin >> choice;

			if (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n')
			{
				cout << "\nInvalid Choice!\n";
				cout << "Please enter Y or N.\n";
			}
		} while (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n');

	} while (choice == 'Y' || choice == 'y');
}

// ================= Display Questions =================

void displayQuestions()
{
	if (totalQuestions == 0)
	{
		cout << "\nNo Question Found.\n";
		return;
	}

	cout << "=====================================\n";
	cout << "Total Questions : " << totalQuestions << endl;
	cout << "=====================================\n\n";

	for (int i = 0; i < totalQuestions; i++)
	{
		cout << "Question No " << questionId[i] << " : " << questionText[i] << endl;
		cout << "   A. " << optionA[i] << endl;
		cout << "   B. " << optionB[i] << endl;
		cout << "   C. " << optionC[i] << endl;
		cout << "   D. " << optionD[i] << endl;
		cout << "Correct Option : " << correctOption[i] << endl;
		cout << "Marks          : " << marks[i] << endl;
		cout << "-------------------------------------\n";
	}

	cout << "	End of Record\n";
	cout << "-------------------------------------\n";
	system("pause");
	system("cls");
}

// ================= Search Question =================

void searchQuestion()
{
	char choice;

	if (totalQuestions == 0)
	{
		cout << "\nNo Question Record Found!\n";
		return;
	}

	do
	{
		int searchId;
		bool found = false;

		searchId = getValidInt("\nEnter Question No to Search : ");

		for (int i = 0; i < totalQuestions; i++)
		{
			if (questionId[i] == searchId)
			{
				found = true;

				cout << "\nQuestion Found\n";
				cout << "---------------------------\n";
				cout << "Question No " << questionId[i] << " : " << questionText[i] << endl;
				cout << "   A. " << optionA[i] << endl;
				cout << "   B. " << optionB[i] << endl;
				cout << "   C. " << optionC[i] << endl;
				cout << "   D. " << optionD[i] << endl;
				cout << "Correct Option : " << correctOption[i] << endl;
				cout << "Marks          : " << marks[i] << endl;

				break;
			}
		}

		if (found == false)
		{
			cout << "\nQuestion Not Found.\n";
		}

		do
		{
			cout << "\nDo You Want To Search Another Question? (Y/N): ";
			cin >> choice;

			if (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n')
			{
				cout << "\nInvalid Choice!";
				cout << "\nPlease Enter Y or N.\n";
			}
		} while (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n');

	} while (choice == 'Y' || choice == 'y');
}

// ================= Update Question =================

void updateQuestion()
{
	char choice;

	if (totalQuestions == 0)
	{
		cout << "\nNo Question Record Found\n";
		return;
	}

	do
	{
		int updateId;
		bool found = false;

		updateId = getValidInt("\nEnter Question No to Update : ");

		for (int i = 0; i < totalQuestions; i++)
		{
			if (questionId[i] == updateId)
			{
				found = true;

				cout << "\nEnter New Question Data\n";

				cout << "Enter Question : ";
				cin.ignore();
				getline(cin, questionText[i]);

				cout << "Enter Option A : ";
				getline(cin, optionA[i]);

				cout << "Enter Option B : ";
				getline(cin, optionB[i]);

				cout << "Enter Option C : ";
				getline(cin, optionC[i]);

				cout << "Enter Option D : ";
				getline(cin, optionD[i]);

				do
				{
					correctOption[i] = getValidChar("Enter Correct Option (A/B/C/D) : ");

					if (!validOption(correctOption[i]))
					{
						cout << "\nInvalid Option!\n";
						cout << "Please Enter A, B, C or D.\n\n";
					}
				} while (!validOption(correctOption[i]));

				do
				{
					marks[i] = getValidInt("Enter Marks for this Question : ");

					if (marks[i] <= 0)
					{
						cout << "\nInvalid Marks!\n";
						cout << "Marks must be greater than 0.\n\n";
					}
				} while (marks[i] <= 0);

				saveQuestionsToFile();

				cout << "\nQuestion Updated Successfully.\n\n";

				break;
			}
		}

		if (found == false)
		{
			cout << "\nQuestion Not Found.\n";
		}

		do
		{
			cout << "\nDo You Want To Update Another Question? (Y/N): ";
			cin >> choice;

			if (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n')
			{
				cout << "\nInvalid Choice!";
				cout << "\nPlease Enter Y or N.\n";
			}
		} while (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n');

	} while (choice == 'Y' || choice == 'y');
}

// ================= Delete Question =================

void deleteQuestion()
{
	char choice;

	if (totalQuestions == 0)
	{
		cout << "\nNo Question Record Found!\n";
		return;
	}

	do
	{
		int deleteId;
		bool found = false;

		deleteId = getValidInt("\nEnter Question No to Delete : ");

		for (int i = 0; i < totalQuestions; i++)
		{
			if (questionId[i] == deleteId)
			{
				found = true;

				for (int j = i; j < totalQuestions - 1; j++)
				{
					questionText[j] = questionText[j + 1];
					optionA[j] = optionA[j + 1];
					optionB[j] = optionB[j + 1];
					optionC[j] = optionC[j + 1];
					optionD[j] = optionD[j + 1];
					correctOption[j] = correctOption[j + 1];
					marks[j] = marks[j + 1];
				}

				totalQuestions--;

				// Re-number remaining questions serially
				for (int k = 0; k < totalQuestions; k++)
				{
					questionId[k] = k + 1;
				}

				saveQuestionsToFile();

				cout << "\nQuestion Deleted Successfully.\n";

				break;
			}
		}

		if (found == false)
		{
			cout << "\nQuestion Not Found.\n";
		}

		do
		{
			cout << "\nDo You Want To Delete Another Question? (Y/N): ";
			cin >> choice;

			if (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n')
			{
				cout << "\nInvalid Choice!";
				cout << "\nPlease Enter Y or N.\n";
			}
		} while (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n');

	} while (choice == 'Y' || choice == 'y');
}

// ================= Take Exam =================

void takeExam()
{
	if (totalQuestions == 0)
	{
		cout << "\nNo Questions Available For Exam!\n";
		return;
	}

	string sName;
	int sRoll;
	int obtained = 0;
	int total = 0;
	char userAnswer;

	cout << "=============================\n";
	cout << "        START EXAM\n";
	cout << "=============================\n\n";

	cout << "Enter Your Name : ";
	cin.ignore();
	getline(cin, sName);

	sRoll = getValidInt("Enter Your Roll No : ");

	cout << "\nTotal Questions : " << totalQuestions << endl;
	cout << "-------------------------------------\n\n";

	for (int i = 0; i < totalQuestions; i++)
	{
		cout << "Q" << (i + 1) << ". " << questionText[i] << endl;
		cout << "   A. " << optionA[i] << endl;
		cout << "   B. " << optionB[i] << endl;
		cout << "   C. " << optionC[i] << endl;
		cout << "   D. " << optionD[i] << endl;

		do
		{
			userAnswer = getValidChar("Your Answer (A/B/C/D) : ");

			if (!validOption(userAnswer))
			{
				cout << "\nInvalid Option!\n";
				cout << "Please Enter A, B, C or D.\n\n";
			}
		} while (!validOption(userAnswer));

		if (toupper(userAnswer) == toupper(correctOption[i]))
		{
			obtained = obtained + marks[i];
			cout << "Correct Answer!\n\n";
		}
		else
		{
			cout << "Wrong Answer! Correct Option was " << correctOption[i] << "\n\n";
		}

		total = total + marks[i];
	}

	float pct = (float)obtained / (float)total * 100;

	studentName[totalResults] = sName;
	studentRoll[totalResults] = sRoll;
	obtainedMarks[totalResults] = obtained;
	totalMarks[totalResults] = total;
	percentage[totalResults] = pct;
	grade[totalResults] = calculateGrade(pct);

	totalResults++;

	saveResultsToFile();

	cout << "=============================\n";
	cout << "        EXAM RESULT\n";
	cout << "=============================\n";
	cout << "Name           : " << sName << endl;
	cout << "Roll No        : " << sRoll << endl;
	cout << "Obtained Marks : " << obtained << " / " << total << endl;
	cout << "Percentage     : " << pct << " %" << endl;
	cout << "Grade          : " << grade[totalResults - 1] << endl;
	cout << "=============================\n";

	system("pause");
	system("cls");
}

// ================= Display Results =================

void displayResults()
{
	if (totalResults == 0)
	{
		cout << "\nNo Result Found.\n";
		return;
	}

	cout << "=====================================\n";
	cout << "Total Results : " << totalResults << endl;
	cout << "=====================================\n\n";

	for (int i = 0; i < totalResults; i++)
	{
		cout << "Result No      : " << i + 1 << endl;
		cout << "Name           : " << studentName[i] << endl;
		cout << "Roll No        : " << studentRoll[i] << endl;
		cout << "Obtained Marks : " << obtainedMarks[i] << " / " << totalMarks[i] << endl;
		cout << "Percentage     : " << percentage[i] << " %" << endl;
		cout << "Grade          : " << grade[i] << endl;
		cout << "-------------------------------------\n";
	}

	cout << "	End of Record\n";
	cout << "-------------------------------------\n";
	system("pause");
	system("cls");
}

// ================= Grade Calculation =================

string calculateGrade(float pct)
{
	if (pct >= 90)
		return "A+";
	else if (pct >= 80)
		return "A";
	else if (pct >= 70)
		return "B";
	else if (pct >= 60)
		return "C";
	else if (pct >= 50)
		return "D";
	else
		return "F";
}

// ================= Validation Helpers =================

bool validOption(char opt)
{
	char o = toupper(opt);
	return (o == 'A' || o == 'B' || o == 'C' || o == 'D');
}

int getValidInt(string message)
{
	int value;

	while (true)
	{
		cout << message;

		if (cin >> value)
		{
			return value;
		}

		cout << "\nInvalid Input!";
		cout << "\nPlease Enter Numbers Only.\n\n";

		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
}

char getValidChar(string message)
{
	char value;

	cout << message;
	cin >> value;

	return value;
}

// ================= File Handling: Questions =================

void saveQuestionsToFile()
{
	ofstream file("Questions.txt");

	if (!file)
	{
		cout << "Error Opening File";
		return;
	}

	file << "Total Questions : " << totalQuestions << endl;
	file << "=============================\n\n";

	for (int i = 0; i < totalQuestions; i++)
	{
		file << "Question No	: " << questionId[i] << endl;
		file << "Question	: " << questionText[i] << endl;
		file << "OptionA		: " << optionA[i] << endl;
		file << "OptionB		: " << optionB[i] << endl;
		file << "OptionC		: " << optionC[i] << endl;
		file << "OptionD		: " << optionD[i] << endl;
		file << "Correct		: " << correctOption[i] << endl;
		file << "Marks		: " << marks[i] << endl;
		file << "-----------------------------" << endl;
	}

	file.close();
}

void loadQuestionsFromFile()
{
	totalQuestions = 0;

	ifstream file("Questions.txt");

	if (!file)
	{
		return;
	}

	string line;

	while (getline(file, line))
	{
		if (line.find("Question No") != string::npos)
		{
			questionId[totalQuestions] = stoi(getValue(line));
		}

		if (line.find("Question") != string::npos && line.find("Question No") == string::npos)
		{
			questionText[totalQuestions] = getValue(line);
		}

		if (line.find("OptionA") != string::npos)
		{
			optionA[totalQuestions] = getValue(line);
		}

		if (line.find("OptionB") != string::npos)
		{
			optionB[totalQuestions] = getValue(line);
		}

		if (line.find("OptionC") != string::npos)
		{
			optionC[totalQuestions] = getValue(line);
		}

		if (line.find("OptionD") != string::npos)
		{
			optionD[totalQuestions] = getValue(line);
		}

		if (line.find("Correct") != string::npos)
		{
			correctOption[totalQuestions] = getValue(line)[0];
		}

		if (line.find("Marks") != string::npos)
		{
			marks[totalQuestions] = stoi(getValue(line));
			totalQuestions++;
		}
	}

	file.close();
}

// ================= File Handling: Results =================

void saveResultsToFile()
{
	ofstream file("Results.txt");

	if (!file)
	{
		cout << "Error Opening File";
		return;
	}

	file << "Total Results : " << totalResults << endl;
	file << "=============================\n\n";

	for (int i = 0; i < totalResults; i++)
	{
		file << "Name		: " << studentName[i] << endl;
		file << "Roll No		: " << studentRoll[i] << endl;
		file << "Obtained	: " << obtainedMarks[i] << endl;
		file << "Total		: " << totalMarks[i] << endl;
		file << "Percentage	: " << percentage[i] << endl;
		file << "Grade		: " << grade[i] << endl;
		file << "-----------------------------" << endl;
	}

	file.close();
}

void loadResultsFromFile()
{
	totalResults = 0;

	ifstream file("Results.txt");

	if (!file)
	{
		return;
	}

	string line;

	while (getline(file, line))
	{
		if (line.find("Name") != string::npos)
		{
			studentName[totalResults] = getValue(line);
		}

		if (line.find("Roll No") != string::npos)
		{
			studentRoll[totalResults] = stoi(getValue(line));
		}

		if (line.find("Obtained") != string::npos)
		{
			obtainedMarks[totalResults] = stoi(getValue(line));
		}

		if (line.find("Total") != string::npos)
		{
			totalMarks[totalResults] = stoi(getValue(line));
		}

		if (line.find("Percentage") != string::npos)
		{
			percentage[totalResults] = stof(getValue(line));
		}

		if (line.find("Grade") != string::npos)
		{
			grade[totalResults] = getValue(line);
			totalResults++;
		}
	}

	file.close();
}
