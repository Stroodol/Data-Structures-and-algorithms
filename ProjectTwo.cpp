// Shawna Freire
// CS 300 PRoject Two
//

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>


using namespace std;

//structure for courses
struct Course {
    string courseNum; //unique identifier
    string name;
    string prereq1;
    string prereq2;

};

//structure for binary search tree
struct Node {
    Course course;
    Node* left;
    Node* right;

    //default constructor 
    Node() {
        left = nullptr;
        right = nullptr;
    }

    //initialise with course
    Node(Course aCourse) : Node() {
        course = aCourse;
    }
};
//binary search tree class 
class BinarySearchTree {
private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);

public:
    BinarySearchTree();
    void InOrder();
    void Insert(Course course);
    Course Search(string courseNum);

};

//default constructor
BinarySearchTree::BinarySearchTree() {
    //initialize root
    root = nullptr;
}
//traverse binary tree in order
void BinarySearchTree::InOrder() {
    //call inOrder function
    inOrder(root);
}
//insert a course
void BinarySearchTree::Insert(Course course) {
    // if root is empty
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        //call add node
        addNode(root, course);
    }
}
//search for a course
Course BinarySearchTree::Search(string courseNum) {
    //set current to root
    Node* cur = root;

    //loop until match is found or bottom of tree
    while (cur != nullptr) {
        //if match is found
        if (cur->course.courseNum == courseNum) {
            return cur->course;
        }
        //if course is smaller than current node
        else if (cur->course.courseNum > courseNum) {
            cur = cur->left;
        }
        //if course is larger than current node
        else if (cur->course.courseNum < courseNum) {
            cur = cur->right;
        }
    }
    //if course is not found
    Course course;
    return course;
}
//add course to tree
void BinarySearchTree::addNode(Node* node, Course course) {
    //make temporary node to hold the current node
    Node* cur = node;
    //make new node
    Node* newNode = new Node(course);

    //cycle through whole tree
    while (cur != nullptr) {
        //if current node is greater than new node
        if (cur->course.courseNum > course.courseNum) {
            //if left is empty
            if (cur->left == nullptr) {
                //make left point to new node
                cur->left = newNode;
                //make current equal nullptr
                cur = nullptr;
            }
            else {
                //move down the tree
                cur = cur->left;
            }
        }
        //else current node is less than new node
        else {
            //if right is empty
            if (cur->right == nullptr) {
                //make right point to new node
                cur->right = newNode;
                //make current equal nullptr
                cur = nullptr;

            }
            else {
                //move down the tree
                cur = cur->right;
            }
        }
    }
}
//print out tree in order
void BinarySearchTree::inOrder(Node* node) {
    //if node is not null
    if (node != nullptr) {
        //go left
        inOrder(node->left);
        //print out node
        if (node->course.courseNum != "" && node->course.name != "")
            cout << node->course.courseNum << ", " << node->course.name << endl;
        //go right
        inOrder(node->right);
    }
}
//load file
void loadCourses(BinarySearchTree* bst) {
    //open file
    ifstream myFile;
    myFile.open("CS 300 ABCU_Advising_Program_Input.csv");
    //create string vector for row
    vector<string> row;
    //create strings for getting line and words
    string line;
    string word;

    while (myFile.good()) {
        //cout << "entered while statement";
        //empty row to put new row in
        row.clear();

        //get entire line from file
        getline(myFile, line);

        //seperate line
        stringstream s(line);

        //put words in row vector
        while (getline(s, word, ',')) {
            //cout << word << endl;
            row.push_back(word);
        }

        Course course;
        //for entire row
        for (int i = 0; i < row.size(); i++) {
            if (i == 0) {
                course.courseNum = row[i];
            }
            if (i == 1) {
                course.name = row[i];
            }
            if (i == 2) {
                course.prereq1 = row[i];
            }
            if (i == 3) {
                course.prereq2 = row[i];
            }
        }
        //insert course into binary tree
        bst->Insert(course);
        
    }
    //close file
    myFile.close();
}
//display a specfic course
void displayCourse(Course course) {
    cout << course.courseNum << ", " << course.name << endl;
    if (!course.prereq1.empty()) {
        cout << "Prerequisites: " << course.prereq1;
        if (!course.prereq2.empty()) {
            cout << ", " << course.prereq2;
        }
        cout << endl;
    }
}


int main()
{
    //create new binary tree 
    BinarySearchTree* bst;
    bst = new BinarySearchTree();
    Course course;

    int i = 0;
    string courseNum;

    while (i != 9) {
        //print out menu
        cout << "Menu: " << endl <<
            "1: Load Courses" << endl <<
            "2: Print Courses" << endl <<
            "3: Print Course and prerequisites" << endl <<
            "9: Exit Menu" << endl;
        cin >> i;

        switch (i){
        //load courses into binary search tree
        case 1:
            cout << "Loading in Courses..." << endl;
            loadCourses(bst);
            break;

        //print out all courses
        case 2:
            bst->InOrder();
            break;

        //search for a specific course
        case 3:
            //ask for course
            cout << "What course do you want to look for? (ex. CSCI200)" << endl;
            cin >> courseNum;
            //call search function
            course = bst->Search(courseNum);
            //if course was found
            if (!course.courseNum.empty()) {
                displayCourse(course);
            }
            else {
                cout << "Course not found." << endl;
            }
            break;

        //exit while statement
        case 9:
            break;

        //if number not on menu was chosen
        default:
            cout << "Incorrect input. Please choose a menu option." << endl;
        }

    }

    cout << "Goodbye." << endl;

    return 0;
}
