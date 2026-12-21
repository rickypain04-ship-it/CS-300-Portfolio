// ProjectTwo.cpp : This file contains the 'main' function. Program execution begins and ends there.
// CS 300 Project 2
// Ricky Pain
// 12/12/2026

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <cctype>
using namespace std;

struct Course {
	string courseNumber;
	string courseTitle;
	vector<string> prerequisites;
};

// Node for binary search tree 
struct Node {
	Course course;
	Node* left;
	Node* right;

		Node(Course c) : course(c), left(nullptr), right(nullptr) {}
};
// Binary Search Tree class
class BinarySearchTree {
private:
	Node* root;

	void addNode(Node* node, Course course);
	void inOrder(Node* node);
	Course* search(Node* node, string courseNumber);

public:
	BinarySearchTree();
	void insert(Course course);
	void printAll();
	Course* search(string courseNumber);
};

// Constuctor 
BinarySearchTree::BinarySearchTree() {
	root = nullptr;
};

// Insert course into tree
void BinarySearchTree::insert(Course course) {
	if (root == nullptr) {
		root = new Node(course);
	}
	else {
		addNode(root, course);
	}
}

// Recursive helper to add a node 
void BinarySearchTree::addNode(Node* node, Course course) {
	if (course.courseNumber < node->course.courseNumber) {
		if (node->left == nullptr) {
			node->left = new Node(course);
		}
		else {
			addNode(node->left, course);
		}
	}
	else {
		if (node->right == nullptr) {
			node->right = new Node(course);
		}
		else {
			addNode(node->right, course);
		}
	}
}

// Print all courses in alphanumeric order (in-order traversal)
void BinarySearchTree::printAll() {
	inOrder(root);
}

void BinarySearchTree::inOrder(Node* node) {
	if (node != nullptr) {
		inOrder(node->left);
		cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
		inOrder(node->right);
	}
}

// Search for a course by course number 
Course* BinarySearchTree::search(string courseNumber) {
	return search(root, courseNumber);
}

Course* BinarySearchTree::search(Node* node, string courseNumber) {
	if (node == nullptr) {
		return nullptr;
	}
	if (courseNumber == node->course.courseNumber) {
		return &node->course;
	}
	if (courseNumber < node->course.courseNumber) {
		return search(node->left, courseNumber);
	}
	else {
		return search(node->right, courseNumber);
	}
}

// Load CVS file courses into the tree
void loadCourses(string fileName, BinarySearchTree* bst) {
	ifstream file(fileName);

	if (!file.is_open()) {
		cout << "Error: Could not open file." << endl;
		return;
	}

	string line;
	while (getline(file, line)) {
		stringstream ss(line);
		string token;
		vector<string> tokens;

		// Split the line by commas
		while (getline(ss, token, ',')) {
			if (!token.empty()) {
				tokens.push_back(token);
			}
		}
		if (tokens.size() >= 2) {
			Course course;
			course.courseNumber = tokens[0];
			course.courseTitle = tokens[1];

			// Add any prerequisites 
			for (int i = 2; i < tokens.size(); i++) {
				course.prerequisites.push_back(tokens[i]);
			}
			bst->insert(course);
		}
	}

	file.close();
	cout << "Courses loaded successfully." << endl;
}

void displayMenu(BinarySearchTree* bst) {
	int choice = 0;
	string fileName;
	string courseNumber;

	cout << "Welcome to the course planner." << endl;

	while (choice != 9) {
		cout << endl;
		cout << "1. Load Data Structure." << endl;
		cout << "2. Print Course List" << endl;
		cout << "3. Print Course." << endl;
		cout << "9. Exit" << endl;
		cout << endl;
		cout << "What would you like to do? ";
		cin >> choice;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "Invaild input Please enter a number." << endl;
			continue;
		}

		switch (choice) {
		case 1:
			cout << "Enter the file name: ";
			getline(cin >> ws, fileName);
			loadCourses(fileName, bst);
			break;

		case 2:
			cout << "Here is a sample schedule:" << endl << endl;
			bst->printAll();
			break;

		case 3: {
			cout << "What course do you want to know about? ";
			cin >> courseNumber;
			Course* course = bst->search(courseNumber);
			if (course != nullptr) {
				cout << course->courseNumber << ", " << course->courseTitle << endl;
				cout << "Prerequisites: ";
				if (course->prerequisites.empty()) {
					cout << "None\n";
				}
				else {
					for (size_t i = 0; i < course->prerequisites.size(); i++) {
						Course* prereq = bst->search(course->prerequisites[1]);
						if (prereq != nullptr) {
							cout << prereq->courseNumber << " (" << prereq->courseTitle << ")";

						}
						else {
							cout << course->prerequisites[1];
						}
						if (i < course->prerequisites.size() - i) cout << ", ";
					}
					cout << endl;
				}
			}
			
			else {
				cout << "Course not found.\n";
			}
				break;
			}
	
		case 9: {
			cout << "Thank you for using the course planner!\n";
			  break;
		}
		default:
			cout << choice << " is not a valid option.\n";
			break;
		}
	}
}
int main() {
	BinarySearchTree* bst = new BinarySearchTree();
	displayMenu(bst);
	return 0;
}