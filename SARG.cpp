// Saniya Zahra F2025266518

// Header Files
#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

// =======Function Prototypes=======
// Input Validation Functions
void input(int *num);
void input(string *str);
void input(float *num);
void input(int *num, int min, int max, string errorMsg);
void input(float *num, float min, float max, string errorMsg);

// Filehandling Functions
void viewFile(string name);

// Formatting Functions
string line();
string line2x();

// Login Section
bool login(); 
void loadUsers();
bool authentication(int id, string key);
void block(int* id);
void unblock(int *id);

// Menu Section
void menu();
void menuChoice(int opt);

// Menu Functions
// Viewing Previous Records
void viewRecord(); // main record viewing function
void viewClass();
void viewSubject();
void viewStudent();

// Creating New Records
void createRecord(); // main record creation function
void reallocate();
void sbjData();
void stdData();
void assessments();
void marksEntry(); // marks entry functions
void manualMarks();
void randomMarks();
void totalMarksCalculation(); // calculation functions
void grade();
void absoluteGrade();
void relativeGrade();
void gradePointsCalculation();
void SGPA();
void CGPA();
void randomPGPA(); // previous gpa functions
void manualPGPA();

// Reports Generation Function
void generateReports();
void classReport();
void sbjReport();
void stdReport();

// Merit Awards Functions
void awardList();
void sortData(); // data sorting function
void rectorAward();
void deanAward();
void award();
void viewAwardList();

// System Settings Function
void systemSettings(int id, string role);

// Logout and Exiting Functions 
void logout();
void exiting();
void freeMemory();

// Global Variables

// Login Section Variables
const int maxUsers = 10;
int userNo[maxUsers];
string userNames[maxUsers];
string passwords[maxUsers];
string status[maxUsers];
string roles[maxUsers];

// Record Variables
string degree;
string session;
string classfile;
int semester;
int prevCredits;
const int maxAssessment = 3; 
string *sbj = NULL;
int* crHrs = NULL;
string* stdID = NULL;
string assessment[maxAssessment];
float weightage[maxAssessment];
float*** marks = NULL;
float** totalMarksArray = NULL; 
float** subjGPA = NULL;
float** gradePointsArray = NULL; 
float* previousCGPA = NULL;
float* sgpa = NULL;
float* cgpa = NULL;
float* sortedGPA = NULL; 
string *sortedID = NULL;
int stdCount = 0;
int sbjCount = 0;
int assessmentCount = 3;

// Merit Awards Variables
string *rectors = NULL;
int rectorAwardees = 0; 
int deanAwardees = 0;
float *deanGPA = NULL;
string *deanID = NULL;
string *awards = NULL;
string role;
int currentUserIndex = -1;

// Main Function
int main() {
    cout << line2x() << "\n";
    cout << "=================================================SARG=====================================================\n";
    cout << "Student Academic Record Generator";
    cout << "\n" << line() << "\n";
    srand(time(0)); 
    
    while (true) {
        if (!login()) {
            return 0;
        }
        while (currentUserIndex >= 0) {
            menu();
        }
    }
    return 0;
}

// Input Validation Functions
/*
	These Functions are used to validate entered dat during input process.
	They perform following functions
	Check if the data entered is valid (i.e, not empty , etc)
	Check if the data entered is in valid range
	Prevent the program from further execution until valid data is entered
	Terminate the program in case of several invalid input attempts
*/
void input(int *num) {
    int attempts = 0;
    while (true) {
        cin >> *num;
        if (!cin.fail()) {
            break;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid Input\n";
        attempts++;
        if (attempts > 5) {
            cout << "Too many invalid inputs. Exiting Program...\n";
            exit(0);
        }
    }
}

void input(float *num) {
    int attempts = 0;
    while (true) {
        cin >> *num;
        if (!cin.fail()) {
            break;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid Input\n";
        attempts++;
        if (attempts > 5) {
            cout << "Too many invalid inputs. Exiting Program...\n";
            exit(0);
        }
    }
}

void input(string *str) {
    int attempts = 0;
    cin >> ws; 
    getline(cin, *str);
    while ((*str).empty()) {
        cout << "Input can't be empty. Enter Again :";
        getline(cin, *str);
        attempts++;
        if (attempts > 5) {
            cout << "Too many invalid inputs. Exiting Program...\n";
            exit(0);
        }
    }
}

void input(int *num, int min, int max, string errorMsg) {
    int attempts = 0;
    while (true) {
        input(num);
        if (*num >= min && *num <= max) {
            break;
        }
        cout << errorMsg << endl;
        attempts++;
        if (attempts > 5) {
            cout << "Too many invalid inputs. Exiting Program...\n";
            exit(0);
        }
    }
}

void input(float *num, float min, float max, string errorMsg) {
    int attempts = 0;
    while (true) {
        input(num);
        if (*num >= min && *num <= max) {
            break;
        }
        cout << errorMsg << endl;
        attempts++;
        if (attempts > 5) {
            cout << "Too many invalid inputs. Exiting Program...\n";
            exit(0);
        }
    }
}
// Filehandling Functions
/*
	The function viewFile reduces the program length by handling file reading function,
	so i can call it instead of writing the whole code for file reading again.
*/
void viewFile(string filename){
    ifstream inFile(filename);
    if (!inFile) {
        cout << "Record: '" << filename << "' doesn't exist." << endl;
        return; 
    }
    
    string lineStr;
    cout << "\n" << line2x() << "\n";
    cout << "Displaying " << filename << ":\n";
    cout << line2x() << "\n";
    while (getline(inFile, lineStr)) {
        cout << lineStr << endl;
    }
    cout << line2x() << "\n";
    inFile.close();
}

// Formatting Functions
/*
	These Functions are used to beautify and clarify the output.
*/
string line() {
    return "__________________________________________________________________________________________________________";
}

string line2x() {
    return "==========================================================================================================";
}

// Login Section
/*
	These Functions handle user authentication procedure to prevent unauthorised access to the software.
	They also help in clarifying the access range of the user.
*/
bool login() {
    loadUsers();
    int attempts = 0;
    bool loggedIn = false;
    currentUserIndex = -1;
    
    while (!loggedIn) {
        int id;
        string key;
        cout << "\n" << line2x() << "\n";
        cout << setw(40) << left << "SARG LOGIN PAGE" << "\n";
        cout << line2x() << "\n";
        cout << setw(30) << left << "Enter User ID :";
        input(&id, 1, maxUsers, "User ID must be between 001 -" + to_string(maxUsers) + ".");
        cout << setw(30) << left << "Enter Password :";
        input(&key);
        attempts++;
        
        if (authentication(id, key)) {
            cout << line2x() << "\n";
            cout << "WELCOME TO SARG: " << userNames[currentUserIndex] << " (" << roles[currentUserIndex] << ")\n";
            cout << line2x() << "\n";
            loggedIn = true;
            role = roles[currentUserIndex];
        } else {
            if (attempts >= 5) {
                block(&id);
                cout << "Maximum login attempts reached. Account ID " << id << " has been blocked.\n";
                exit(0);
            }
        }
    }
    return loggedIn;
}

void loadUsers() {
    ifstream in("login.txt");
    if (!in) {
        cout << "Error Loading User Database. Try Again Later...\n";
        exit(1);
    }
    int i = 0;
    while (i < maxUsers && (in >> userNo[i] >> status[i] >> userNames[i] >> passwords[i] >> roles[i])) {
        in.ignore(1000, '\n');
        i++;
    }
    in.close();
}

bool authentication(int id, string key) {
    for (int i = 0; i < maxUsers; i++) {
        if (userNo[i] == id) {
            if (status[i] == "Blocked") { 
                cout << "Your Account is Blocked. Please Contact an Admin...\n";
                currentUserIndex = -1;
                return false;
            }
            if (passwords[i] == key) {
                currentUserIndex = i;
                return true;
            }
        }
    }
    cout << "Invalid Login Credentials. \n";
    currentUserIndex = -1;
    return false;
}

// Menu Section
void menu() {
    int choice;
    cout << "\n" << line2x() << "\n";
    cout << setw(30) << left << "MAIN MENU" << "\n";
    cout << line2x() << "\n";
    cout << setw(35) << left << "1) View Previous Record" << "\n";
    cout << setw(35) << left << "2) Create New Record" << "\n";
    cout << setw(35) << left << "3) View Awards List" << "\n";
    cout << setw(35) << left << "4) System Settings" << "\n";
    cout << setw(35) << left << "5) Logout" << "\n";
    cout << setw(35) << left << "6) Exit" << "\n";
    cout << line() << "\n";
    input(&choice, 1, 6, "You can select only an option between 1 & 6.");
    menuChoice(choice);
}

void menuChoice(int opt) {
    switch (opt) {
        case 1:
            viewRecord();
            break;
        case 2:
            createRecord();
            break;
        case 3:
            viewAwardList();
            break;
        case 4:
            systemSettings(currentUserIndex, role);
            break;
        case 5:
            logout();
            break;
        case 6:
            exiting();
            break;
        default:
            menu();
    }
}

// Menu Functions
// Viewing Previous Records
/*
	These Functions are used to view previously saved records of classes, students and subjects
*/
void viewRecord() {
    int choice;
    cout << "Select the record you want to view (1-3):\n"
         << "1) Class Record\n"
         << "2) Subject Record\n"
         << "3) Student Record\n";
    input(&choice, 1, 3, "You can choose an option between 1 & 3 only");
    
    if (choice == 1)
        viewClass();
    else if (choice == 2)
        viewSubject();
    else
        viewStudent();
}

void viewClass() {
    string dgr, ssn;
    int sem;
    cout << "Enter the degree program (e.g, BSCS):";
    input(&dgr);
    cout << "Enter the session (e.g, F2025) :";
    input(&ssn);
    cout << "Enter the semester (1-8) :";
    input(&sem, 1, 8, "Choose a semester between 1 & 8");
    
    string filename = "Classes_Record/" + dgr + "_" + ssn + "_S" + to_string(sem) + ".txt";
    cout << "\n[Status] Opening class file: " << filename << "...\n";
    viewFile(filename);
}

void viewSubject() {
    string dgr, ssn;
    int sem, sbjChoice;
    cout << "Enter the degree program (e.g, BSCS):";
    input(&dgr);
    cout << "Enter the session (e.g, F2025) :";
    input(&ssn);
    cout << "Enter the semester (1-8) :";
    input(&sem, 1, 8, "Choose a semester between 1 & 8");
    cout << "Enter the subject no (1-10):";
    input(&sbjChoice, 1, 10, "Choose a subject between 1 & 10");
    
    string sbjCode;
    if (sbjChoice < 10)
        sbjCode = "SBJ-00" + to_string(sbjChoice);
    else
        sbjCode = "SBJ-0" + to_string(sbjChoice);
        
    string filename = "Subjects_Record/" +  dgr + "_" + ssn + "_S" + to_string(sem) + "_" + sbjCode + "_Report.txt";
    cout << "\n[Status] Opening subject file: " << filename << "...\n";
    viewFile(filename);
}

void viewStudent() {
    string targetID;
    int sem;
    cout << "Enter Student ID (e.g., BSCSF2025001):";
    input(&targetID);
    cout << "Enter Semester (1-8):";
    input(&sem, 1, 8, "Enter a semester between 1 & 8");
    
    string filename = "Students_Record/" + targetID + "_" + to_string(sem) + "_Report.txt";
    cout << "\n[Status] Opening student file: " << filename << "...\n";
    viewFile(filename);
}

// Creating New Records
/*
	These functions are used to create new records 
*/
// This function is used to dynamically reallocate memory to NULL pointers
void reallocate(){
	stdID = new string[stdCount];
	awards = new string[stdCount];
	previousCGPA = new float[stdCount];
	sgpa = new float[stdCount];
	cgpa = new float[stdCount];
	sortedGPA = new float[stdCount];
	sortedID = new string[stdCount];
	rectors = new string[stdCount];
	deanGPA = new float[stdCount];
	deanID = new string[stdCount];
	
	marks = new float**[stdCount];
	for (int i = 0; i < stdCount; ++i) {
		marks[i] = new float*[sbjCount];
		for (int j = 0; j < sbjCount; ++j) {
			marks[i][j] = new float[assessmentCount];
		}
	}
	
	totalMarksArray = new float*[stdCount];
	subjGPA = new float*[stdCount];
	gradePointsArray = new float*[stdCount];
	for (int i = 0; i < stdCount; ++i) {
		totalMarksArray[i] = new float[sbjCount];
		subjGPA[i] = new float[sbjCount];
		gradePointsArray[i] = new float[sbjCount];
	}
}
// This is the main Function for records creation, it handles the flow of the record creation functions
void createRecord() {
    cout << "\n" << line() << "\n";
    cout << "Enter Degree Program (e.g, BSCS):";
    input(&degree);
    cout << "Enter Session (e.g, F2025):";
    input(&session);
    cout << "Enter Semester (1-8):";
    input(&semester, 1, 8, "Semesters can be only between 1 & 8");
    if(semester > 1){
    	int maxCr = (semester - 1) * 21;
    	int minCr = (semester - 1) * 15;
	    cout << "Enter Previous completed credit hours:";
    	input(&prevCredits, minCr, maxCr, "Previous Credit Hours Must be between " + to_string(minCr) + " & " + to_string(maxCr));
	}
    cout << "\n" << line() << "\n";
    
    classfile = "Classes_Record/" + degree + "_" + session + "_S" + to_string(semester) + ".txt";
    
    cout << "\nStep 1: Setting up the subject details...\n";
    sbjData();
    cout << "\n" << line() << "\n";
    cout << "\nStep 2: Generating the student ID numbers...\n";
    stdData();
    cout << "\nStep 3: Setting assessment rules (Mid: 30%, Final: 40%, Sessional: 30%)...\n";
    assessments();
    cout << "\n" << line() << "\n";
    cout << "\nStep 4: Starting marks entry...\n";
    marksEntry();
    cout << "\n" << line() << "\n";
    cout << "\nStep 5: Adding up the marks for each student...\n";
    totalMarksCalculation();
    cout << "\n" << line() << "\n";
    cout << "\nStep 6: Calculating subject grades...\n";
    grade();
    cout << "\n" << line() << "\n";
    cout << "\nStep 7: Calculating grade points for each subject...\n";
    gradePointsCalculation(); 
    cout << "\n" << line() << "\n";
    cout << "\nStep 8: Calculating SGPA for this semester...\n";
    SGPA();
    cout << "\n" << line() << "\n";
    cout << "\nStep 9: Calculating overall CGPA...\n";
    CGPA(); 
    cout << "\n" << line() << "\n";
    cout << "\nStep 10: Sorting the class by their performance...\n";
    sortData(); 
    cout << "\n" << line() << "\n";
    cout << "\nStep 11: Finding students qualified for the Rector's Award...\n";
    rectorAward(); 
    cout << "\n" << line() << "\n";
    cout << "\nStep 12: Finding students qualified for the Dean's Award...\n";
    deanAward();
    cout << "\n" << line() << "\n";
    cout << "\nStep 13: Assigning awards to student profiles...\n";
    award();
    cout << "\n" << line() << "\n";
    cout << "\nStep 14: Creating and saving report files onto the computer...\n";
    generateReports();
    cout << "\n" << line() << "\n";
    cout << "\nStep 15: Saving record of Merit Awards onto the computer...\n";
    awardList();
    cout << "\n" << line() << "\n";
    cout << "\nDone! Everything has been processed and saved successfully.\n";
    freeMemory();
}

// This Function is used to input and store Information about Subjects like no of subjects, subject codes and their Credit hours
void sbjData() {
    cout << "Select No of Subjects (2-10):";
    input(&sbjCount, 2, 10, "You can have only 2-10 subjects in a semester" );
    
    sbj = new string[sbjCount];
    crHrs = new int[sbjCount];

    cout << "Enter Credit Hours For:" << endl;
    for (int i = 0 ; i < sbjCount ; i++ ) { 
        if (i < 9)
            sbj[i] = "SBJ-00" + to_string(i+1);
        else
            sbj[i] = "SBJ-0" + to_string(i+1);
        cout << sbj[i] << " :";
        input(&crHrs[i], 0, 4, "Cr.Hrs must be between 0-4");
    }

    cout << "[OK] Saved " << sbjCount << " subjects.\n";
}

// This Function is used to input number of students, allocate IDS to them, and allocate memory to arrays according to the number of students
void stdData() {
    cout << "Enter No of Students (10-100):";
    input(&stdCount, 10, 100, "Students can be only between 10 & 100");
    reallocate();
    for (int i = 0 ; i < stdCount ; i ++) {
        int studentNum = i + 1;
        if (studentNum < 10)
            stdID[i] = degree + session + "00"+ to_string(studentNum);
        else if (studentNum < 100)
            stdID[i] = degree + session + "0"+ to_string(studentNum);
        else
            stdID[i] = degree + session + to_string(studentNum);
    }
    cout << "[OK] Created student list from " << stdID[0] << " to " << stdID[stdCount - 1] << ".\n";
}

// This Function stores the information about assessments like their names and weigthages
void assessments() {
    assessmentCount = 3;
    assessment[0] = "Midterm"; assessment[1] = "Final"; assessment[2] = "Sessional";
    weightage[0] = 30.0; weightage[1] = 40.0; weightage[2] = 30.0;
    cout << "[OK] Assessment weights are ready.\n";
}

// Marks Entry & Calculation Functions
// This function is used to select the method for marks entry
void marksEntry() {
    int choice;
    cout << "How do you want to enter the marks?\n";
    cout << "1) Manual Entry (Type them one by one)\n";
    cout << "2) Random Entry (Automatically fill with random numbers for testing)\n";
    input(&choice, 1, 2, "Choose 1 or 2");
    cout << "\n" << line() << "\n";
    if (choice == 1) 
        manualMarks();
    else
        randomMarks();
}
//This function allows the user to enter marks manually
void manualMarks() {
    cout << "Enter student marks (out of 100):" << endl;
    for (int i = 0 ; i < stdCount; i ++) {
        cout << "\n" << line() << "\n";
        cout << "Student " << stdID[i] << endl;
        for (int j = 0 ; j < sbjCount; j ++) {
            cout << "\n" << line() << "\n";
            cout << " Subject " << sbj[j] << endl;
            for (int k = 0 ; k < assessmentCount; k ++) {
                cout << " " << assessment[k] << ": ";
                float tempMark;
                input(&tempMark, 0.0f, 100.0f, "Marks can be between 0 and 100 only.");
                marks[i][j][k] = tempMark * (weightage[k] / 100.0f);
            }
        }
    }
    cout << "[OK] All manual marks registered.\n";
}

//This function helps the user to generate random marks instead of ading all marks manually in order to save time while teting
void randomMarks() {
    cout << "Generating random marks for testing..." << endl;
    for (int i = 0 ; i < stdCount; i ++) {
        for (int j = 0 ; j < sbjCount; j ++) {
            for (int k = 0 ; k < assessmentCount; k ++) {
                marks[i][j][k] = (rand() % 71 + 30) * (weightage[k] / 100.0f);
            }
        }
    }
    cout << "[OK] Random marks generated successfully.\n";
} 

// calculate total marks
void totalMarksCalculation() {
    for (int i = 0; i < stdCount; i++) {
        for (int j = 0; j < sbjCount; j++) {
            totalMarksArray[i][j] = 0.0;
            for (int k = 0; k < assessmentCount; k++) {
                totalMarksArray[i][j] += marks[i][j][k];
            }
        }
    }
    cout << "[OK] Finished adding up all the marks.\n";
}

// Grading Functions
// These Functions are used for grading

// This function is used to select grading method
void grade() {
    cout << "Which grading method do you want to use?\n";
    cout << "1) Absolute Grading (Fixed passing lines)\n";
    cout << "2) Relative Grading (Based on class average)\n";
    int choice;
    input(&choice, 1, 2, "Select 1 or 2");
    
    if (choice == 1) 
        absoluteGrade();
    else
        relativeGrade();
}

// This function calculates grades using an absolute predefined criteria, that uses different classes with predifend class limits and grades the students according to the class range they fall in
void absoluteGrade() {
    cout << "[Running] Calculating grades using standard absolute scale...\n";
    for (int i = 0; i < stdCount; i++) {
        for (int j = 0; j < sbjCount; j++) {
            if (totalMarksArray[i][j] >= 90)
                subjGPA[i][j] = 4.0;
            else if (totalMarksArray[i][j] >= 85)
                subjGPA[i][j] = 3.75;
            else if (totalMarksArray[i][j] >= 80)
                subjGPA[i][j] = 3.5;
            else if (totalMarksArray[i][j] >= 75)
                subjGPA[i][j] = 3.25;
            else if (totalMarksArray[i][j] >= 70)
                subjGPA[i][j] = 3.0;
            else if (totalMarksArray[i][j] >= 65)
                subjGPA[i][j] = 2.75;
            else if (totalMarksArray[i][j] >= 60)
                subjGPA[i][j] = 2.5;
            else if (totalMarksArray[i][j] >= 55)
                subjGPA[i][j] = 2.25;
            else if (totalMarksArray[i][j] >= 50)
                subjGPA[i][j] = 2.0;
            else
                subjGPA[i][j] = 1.5;
        }
    }
}

// This function uses standard normal curve for grading it gives students grades by using mean and standard deviation to find their place in the class
void relativeGrade() {
    cout << "[Running] Calculating grades using relative class average bell curve...\n";
    for (int j = 0; j < sbjCount; j++) { 
        double mean = 0.0, stddev = 0.0;
        for (int i = 0; i < stdCount; i++) {
            mean += totalMarksArray[i][j];
        }
        mean /= stdCount;
        
        for (int i = 0; i < stdCount; i++) {
            stddev += (totalMarksArray[i][j] - mean) * (totalMarksArray[i][j] - mean);
        }
        stddev = sqrt(stddev / stdCount);
        if (stddev == 0) stddev = 0.001; 
        
        for (int i = 0; i < stdCount; i++) {
            if (totalMarksArray[i][j] >= mean + stddev) {
                subjGPA[i][j] = 4.0;
            } else if (totalMarksArray[i][j] >= mean + 0.5 * stddev) {
                subjGPA[i][j] = 3.75;
            } else if (totalMarksArray[i][j] >= mean) {
                subjGPA[i][j] = 3.5;
            } else if (totalMarksArray[i][j] >= mean - 0.5 * stddev) {
                subjGPA[i][j] = 3.25;
            } else if (totalMarksArray[i][j] >= mean - stddev) {
                subjGPA[i][j] = 3.0;
            } else if (totalMarksArray[i][j] >= mean - 1.5 * stddev) {
                subjGPA[i][j] = 2.75;
            } else if (totalMarksArray[i][j] >= mean - 2 * stddev) {
                subjGPA[i][j] = 2.5;
            } else if (totalMarksArray[i][j] >= mean - 2.5 * stddev) {
                subjGPA[i][j] = 2.25;
            } else if (totalMarksArray[i][j] >= mean - 3 * stddev) {
                subjGPA[i][j] = 2.0;
            } else {
                subjGPA[i][j] = 0.0;
            }
        }
    }
}

// This function calculates Grade points by using the credit hours of a subject and its GPA
void gradePointsCalculation() {
    for (int i = 0; i < stdCount; i++) {
        for (int j = 0; j < sbjCount; j++) {
            gradePointsArray[i][j] = subjGPA[i][j] * crHrs[j];
        }
    }
    cout << "[OK] Subject grade points assigned.\n";
}

// This function calculates the semester GPA of the student by using his/her grade points in all courses completed in the following semester
void SGPA() {
    for (int i = 0; i < stdCount; i++) {
        double totalGradePoints = 0.0, totalCredits = 0.0;
        for (int j = 0; j < sbjCount; j++) {
            totalGradePoints += gradePointsArray[i][j];
            totalCredits += crHrs[j];
        }
        sgpa[i] = (totalCredits > 0) ? (totalGradePoints / totalCredits) : 0.0;
    }
    cout << "[OK] Semester SGPA scores calculated.\n";
}

// This function calculate the cumilative GPA of students by using their previous and current semester GPA
void CGPA() {
    double totalCredits = 0.0;
    for (int j = 0; j < sbjCount; j++) {
        totalCredits += crHrs[j];
    }
    if (semester == 1) {
        for (int i = 0; i < stdCount; i++) {
            cgpa[i] = sgpa[i];
        }
        cout << "[OK] Since it's semester 1, CGPA is the same as the SGPA.\n";
    } else {
        int choice;
        cout << "\nSelect a method to enter previous GPA (1 or 2) :\n";
        cout << "1) Random Entry \n";
        cout << "2) Manual Entry \n";
        input(&choice, 1 , 2, "Entry method must be 1 or 2 ");
        if(choice == 1)
        	randomPGPA();
        else
        	manualPGPA();
        cout << "[OK] Finished combining past performance into new global CGPAs.\n";
    }
}
// This function is used to generate previous GPA randomly for testing
void randomPGPA(){
	double totalCredits = 0.0;
	for (int j = 0; j < sbjCount; j++) {
		totalCredits += crHrs[j];
	}
	for (int i = 0; i < stdCount; i++) {
		previousCGPA[i] = ((rand() % 301) / 100.0f) + 1; 
		float totalPoints = (previousCGPA[i] * prevCredits) + (sgpa[i] * totalCredits);
		float totalCompletedCredits = prevCredits + totalCredits;
		cgpa[i] = (totalCompletedCredits > 0) ? (totalPoints / totalCompletedCredits) : 0.0;
	}
}

// This function is used to manually input previous GPAs
void manualPGPA(){
	double totalCredits = 0.0;
	for (int j = 0; j < sbjCount; j++) {
		totalCredits += crHrs[j];
	}
	float inputPrevCGPA; 
	for (int i = 0; i < stdCount; i++) {
		cout << stdID[i] << " : ";
		input(&inputPrevCGPA, 1.5f, 4.0f, "CGPA must be between 1.5 and 4");
		previousCGPA[i] = inputPrevCGPA;
		float totalPoints = (previousCGPA[i] * prevCredits) + (sgpa[i] * totalCredits);
		float totalCompletedCredits = prevCredits + totalCredits;
		cgpa[i] = (totalCompletedCredits > 0) ? (totalPoints / totalCompletedCredits) : 0.0;
	}
}
// Merit Awards Sorting Functions
/*
	These functions are used to sort the gpa's and short list top performers for merit awards
*/
void sortData() {
    for (int i = 0; i < stdCount; i++) {
        sortedGPA[i] = sgpa[i];
        sortedID[i] = stdID[i];
    }
    for (int i = 0; i < stdCount - 1; i++) {
        for (int j = 0; j < stdCount - i - 1; j++) {
            if (sortedGPA[j] < sortedGPA[j+1]) {
                swap(sortedGPA[j], sortedGPA[j+1]);
                swap(sortedID[j], sortedID[j+1]);
            }
        }
    }
    cout << "[OK] Class records sorted from highest to lowest GPA.\n";
}

// This function gives rector awards to 4.00 GPA holder
void rectorAward() {
    rectorAwardees = 0;
    for (int i = 0; i < stdCount ; i++) {
        if (fabs(sortedGPA[i] - 4.0f) < 0.001f) {
            rectors[rectorAwardees] = sortedID[i];
            rectorAwardees++;
        } else {
            break;
        }
    }
    cout << "[OK] Found " << rectorAwardees << " student(s) for the Rector's Award.\n";
}
// This function gives deans awards to 3.7 + GPA holder
void deanAward() {
    deanAwardees = 0;
    for (int i = rectorAwardees; i < stdCount; i++) {
        if (sortedGPA[i] >= 3.7f) {
            deanGPA[deanAwardees] = sortedGPA[i];
            deanID[deanAwardees] = sortedID[i];
            deanAwardees++;
        } else {
            break;
        }
    }
    cout << "[OK] Found " << deanAwardees << " student(s) for the Dean's Award.\n";
}
// This function stores for each ID the award they recieve
void award() {
    for (int i = 0; i < stdCount; i++) {
        if (fabs(sgpa[i] - 4.0f) < 0.001f) {
            awards[i] = "Rector's Award";
        } else if (sgpa[i] >= 3.7f) {
            awards[i] = "Dean's Award";
        } else {
            awards[i] = "No Award";
        }
    }
}
// This function updates the official merit awards lists
void awardList() {
    rectorAward();
    deanAward();
    if(rectorAwardees > 0 || deanAwardees > 0){

    	cout << "[Status] Writing down the official award list to 'Awards_List.txt'...\n";
    	ofstream outFile("Awards_List.txt", ios::app);
    	if (outFile.is_open()) {
        	outFile << line2x() << endl;
        	outFile << "Degree: " << degree << " | Session: " << session << " | Semester: " << semester << endl;
    	    outFile << line() << endl;
        	outFile << setw(20) << left << "Awardee" << setw(10) << "SGPA" << "Award Type" << endl;
    	    outFile << line() << endl;
	        for (int i = 0; i < rectorAwardees; i++) {
            	outFile << setw(20) << left << rectors[i] << setw(10) << "4.00" << "Rector's Award" << endl;
        	}
        	for (int i = 0; i < deanAwardees; i++) {
            	outFile << setw(20) << left << deanID[i] << setw(10) << fixed << setprecision(2) << deanGPA[i] << "Dean's Award" << endl;
        	}
        	outFile << line2x() << endl;
        	outFile.close();
    	    cout << "Merit Awards Database Written to 'Awards_List.txt'\n";
	    } else {
        	cout << "Error Opening Merit Awards File Resource." << endl;
    	}
   	}
}

// Report Generation
// These functions write the data in to files for future use
void generateReports() {
    if (stdCount == 0 || sbjCount == 0) {
        cout << line2x() << "\n";
        cout << "Enter Students and Subjects Data First" << "\n";
        cout << line2x() << "\n";
        return;
    }
    cout << "[Saving] Writing the general class reports...\n";
    classReport();
    cout << "[Saving] Writing individual subject breakdown files...\n";
    sbjReport();
    cout << "[Saving] Writing personalized individual student report cards...\n";
    stdReport();
    cout << line2x() << "\n";
    cout << setw(30) << left << "Reports Generated Successfully" << "\n";
    cout << line2x() << "\n";
}

// This function creates a file with reccord of the class's performance
void classReport() {
    ofstream outFile(classfile, ios::trunc);
    if(!outFile){
    	cout << "Could not create " << classfile << "\n";
    	cout << "Program terminatting due to system error \n";
    	exit(1);
	}
    if (outFile.is_open()) {
        outFile << line2x() << endl;
        outFile << setw(40) << left << "Class Report" << "\n";
        outFile << line2x() << endl;
        outFile << "Degree: " << degree << " | Session: " << session << " | Semester: " << semester << endl;
        outFile << "Students: " << stdCount << " | Subjects: " << sbjCount << endl;
        outFile << line() << endl;
        outFile << setw(18) << left << "Student ID" << setw(10) << "SGPA" << setw(10) << "CGPA" << "Award" << endl;
        outFile << line() << endl;
        for (int i = 0; i < stdCount; i++) {
            outFile << setw(18) << left << stdID[i]
                    << setw(10) << fixed << setprecision(2) << sgpa[i]
                    << setw(10) << fixed << setprecision(2) << cgpa[i]
                    << awards[i] << endl;
        }
        outFile << line2x() << endl;
        outFile.close();
    }
}

// This function creates a record file for each subject report
void sbjReport() {
    for (int i = 0; i < sbjCount; i++) {
        string sbjFile = "Subjects_Record/" + degree + "_" + session + "_S" + to_string(semester) + "_" + sbj[i] + "_Report.txt";
        ofstream outFile(sbjFile, ios::trunc);
        if(!outFile){
    	cout << "Could not create " << sbjFile << "\n";
    	cout << "Program terminatting due to system error \n";
    	exit(1);
		}
        if (outFile.is_open()) {
            outFile << line2x() << endl;
            outFile << setw(40) << left << "Subject Report " << sbj[i] << "\n";
            outFile << line2x() << endl;
            outFile << "Degree: " << degree << " | Session: " << session << " | Semester: " << semester << endl;
            outFile << "Credit Hours: " << crHrs[i] << endl;
            outFile << line() << endl;
            outFile << setw(15) << left << "Student ID"
                    << setw(10) << "Mid"
                    << setw(10) << "Final"
                    << setw(12) << "Sessional"
                    << setw(10) << "Total"
                    << setw(8) << "GPA"
                    << "GradePts" << endl;
            outFile << line() << endl;
            for (int j = 0; j < stdCount; j++) {
                outFile << setw(15) << left << stdID[j]
                        << setw(10) << fixed << setprecision(2) << marks[j][i][0]
                        << setw(10) << fixed << setprecision(2) << marks[j][i][1]
                        << setw(12) << fixed << setprecision(2) << marks[j][i][2]
                        << setw(10) << fixed << setprecision(2) << totalMarksArray[j][i]
                        << setw(8) << fixed << setprecision(2) << subjGPA[j][i]
                        << fixed << setprecision(2) << gradePointsArray[j][i]
                        << endl;
            }
            outFile << line2x() << endl;
            outFile.close();
        }
    }
}

// This function creates a semester result card for each student
void stdReport() {
    for (int i = 0; i < stdCount; i++) {
        string stdFile = "Students_Record/" + stdID[i]+ "_" + to_string(semester) + "_Report.txt";
        ofstream outFile(stdFile, ios::trunc);
        if(!outFile){
    	cout << "Could not create " << stdFile << "\n";
    	cout << "Program terminatting due to system error \n";
    	exit(1);
		}
        if (outFile.is_open()) {
            outFile << line2x() << endl;
            outFile << setw(40) << left << "Student Report " << stdID[i] << "\n";
            outFile << line2x() << endl;
            outFile << "Degree: " << degree << " | Session: " << session << " | Semester: " << semester << " | Award: " << awards[i] << endl;
            outFile << line() << endl;
            outFile << setw(12) << left << "Subject"
                    << setw(10) << "Mid"
                    << setw(10) << "Final"
                    << setw(12) << "Sessional"
                    << setw(10) << "Total"
                    << setw(8) << "GPA"
                    << "GradePts" << endl;
            outFile << line() << endl;
            for (int j = 0; j < sbjCount; j++) {
                outFile << setw(12) << left << sbj[j]
                        << setw(10) << fixed << setprecision(2) << marks[i][j][0]
                        << setw(10) << fixed << setprecision(2) << marks[i][j][1]
                        << setw(12) << fixed << setprecision(2) << marks[i][j][2]
                        << setw(10) << fixed << setprecision(2) << totalMarksArray[i][j]
                        << setw(8) << fixed << setprecision(2) << subjGPA[i][j]
                        << fixed << setprecision(2) << gradePointsArray[i][j]
                        << endl;
            }
            outFile << "\n" << line() << "\n";
            outFile << "CGPA :" << setw(4) << right << fixed << setprecision(2) << cgpa[i] << " | "
                    << "SGPA :" << setw(4) << right << fixed << setprecision(2) << sgpa[i] << " | \n";
            outFile << line2x() << endl;
            outFile.close();
        }
    }
}

// View Award List
void viewAwardList(){
    string filename = "Awards_List.txt";
    viewFile(filename);
}

// Administrative Functions
void systemSettings(int id, string role) {
    if (role != "Admin") {
        cout << "Access Denied: Only users with Admin level authorization can enter Settings.\n";
        return;
    }
    cout << "Access Granted. Opening Admin Panel Options.\n";
    cout << "Select an option:\n";
    cout << "1) Block User\n";
    cout << "2) Unblock User\n";
    int choice;
    input(&choice, 1, 2, "Please select 1 or 2");
    int userId;
    cout << "Enter User ID Target:";
    input(&userId, 1, maxUsers, "User ID must be between 1 and " + to_string(maxUsers) + ".");
    
    if (choice == 1) {
    	if(userId == userNo[id]){
    		cout << "Invalid command. You can't block your own active account...\n";
		}
		else{
			block(&userId);
        	cout << "[Action] Account blocked for User ID: " << userId << ".\n";
        	cout << "User " << userId << " has been blocked successfully." << '\n';
		}
    } else {
        unblock(&userId);
        cout << "[Action] Account unblocked for User ID: " << userId << ".\n";
        cout << "User " << userId << " has been unblocked successfully." << '\n';
    }
}

void block(int *id) {
    for (int i = 0; i < maxUsers; i++) {
        if (userNo[i] == *id) {
            status[i] = "Blocked";
        }
    }
    ofstream fout("login.txt");
    for (int i = 0; i < maxUsers; i++) {
        if (userNo[i] != 0) {
            if (userNo[i] < 10)
                fout << "00" << userNo[i] << " " << status[i] << " " << userNames[i] << " " << passwords[i] << " " << roles[i] << endl;
            else
                fout << "0" << userNo[i] << " " << status[i] << " " << userNames[i] << " " << passwords[i] << " " << roles[i] << endl;
        }
    }
    fout.close();
}

void unblock(int *id) {
    for (int i = 0; i < maxUsers; i++) {
        if (userNo[i] == *id) {
            status[i] = "Active";
        }
    }
    ofstream fout("login.txt");
    for (int i = 0; i < maxUsers; i++) {
        if (userNo[i] != 0) {
            if (userNo[i] < 10)
                fout << "00" << userNo[i] << " " << status[i] << " " << userNames[i] << " " << passwords[i] << " " << roles[i] << endl;
            else
                fout << "0" << userNo[i] << " " << status[i] << " " << userNames[i] << " " << passwords[i] << " " << roles[i] << endl;
        }
    }
    fout.close();
}

// Logout Function
void logout() {
    currentUserIndex = -1;
    ::role = "";
    cout << "Active Session Terminated. Logging out...\n";
}

// Program Termination Function
void exiting() {
    cout << "Closing system application hooks. Exiting...\n";
    exit(0);
}

void freeMemory(){
	delete[] sbj;
	delete[] crHrs;
	delete[] stdID;
	delete[] sgpa;
	delete[] cgpa;
	delete[] sortedGPA;
	delete[] sortedID;
	delete[] rectors;
	delete[] deanID;
	delete[] deanGPA;
	delete[] awards;
	delete[] previousCGPA;
    if (marks != NULL) {
        for (int i = 0; i < stdCount; i++) {
            if (marks[i] != NULL) {
                for (int j = 0; j < sbjCount; j++) {
                    delete[] marks[i][j];
                }
                delete[] marks[i];
            }
        }
        delete[] marks;
    }

    if (totalMarksArray != NULL) {
        for (int i = 0; i < stdCount; i++)
            delete[] totalMarksArray[i];
        delete[] totalMarksArray;
    }

    if (subjGPA != NULL) {
        for (int i = 0; i < stdCount; i++)
            delete[] subjGPA[i];
        delete[] subjGPA;
    }

    if (gradePointsArray != NULL) {
        for (int i = 0; i < stdCount; i++)
            delete[] gradePointsArray[i];
        delete[] gradePointsArray;
    }
    
	sbj = NULL;
    crHrs = NULL;
    stdID = NULL;
    previousCGPA = NULL;
    sgpa = NULL;
    cgpa = NULL;
    sortedGPA = NULL;
    sortedID = NULL;
    rectors = NULL;
    deanGPA = NULL;
    deanID = NULL;
    awards = NULL;
    marks = NULL;
    totalMarksArray = NULL;
    subjGPA = NULL;
    gradePointsArray = NULL;   
}
