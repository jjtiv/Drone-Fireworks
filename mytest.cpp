#include "show.h"
#include <iostream>
#include <random>
using namespace std;

class Tester {
public:
	bool testConstructor(Show & show);
	bool testOverloadedAssignment(Show & show, Show& show2);
	bool testInsert(Show& show, int id);
	bool testClear(Show& show);
	bool testRemove(Show& show, int id);
	bool testRemoveLight(Show& show, int num, int left);
	bool testFindDrone(Show& show, int id);
	bool testCountDrone(Show& show, int num);
	bool testDuplicate(Show& show);
	bool testBalance(Show& show);


private:
};

bool Tester::testConstructor(Show& show) {
	bool result = true;
	result = result && (show.m_root == nullptr);//checks if object is created and empty
	return result;
}
bool Tester::testOverloadedAssignment(Show& show, Show& show2) {
	bool result = true;
	result = result && show.m_root != nullptr;//checks to make sure both lists are non-empty
	cout << result << " ";
	result = result && show2.m_root != nullptr;
	cout << result << " ";
	result = result && show.m_root->getID() == show2.m_root->getID();//checks the IDs to make sure info is right
	cout << result << " ";
	result = result && &show.m_root != &show2.m_root;//checks memory locations to be different
	cout << result << endl;
	return result;
	
}
bool Tester::testBalance(Show& show) {
	bool result = true;
	//checks if the height is no more than a different of 0 or 1 from m_root to its children, messy with nullptrs
	result = result && (show.m_root->getLeft()->getHeight() + 1 == show.m_root->getHeight()) || (show.m_root->getRight()->getHeight() + 1 == show.m_root->getHeight());
	return result;
}
bool Tester::testInsert(Show& show, int id) {
	bool result = true;
	result = result && show.findDrone(id);//see's if the inserted drone can be found
	return result;
}
bool Tester::testDuplicate(Show& show) {
	bool result = true;
	//checks to make sure program doesnt add 2 of the same drone
	result = result && show.m_root->getLeft() == nullptr && show.m_root->getRight() == nullptr;
	return result;
}
bool Tester::testClear(Show& show) {
	bool result = true;
	result = result && show.m_root != nullptr;//checks OG list has stuff
	show.clear();//clears
	result = result && show.m_root == nullptr;//checks to make sure list is empty now
	return result;
}
bool Tester::testRemove(Show& show, int id) {
	bool result = true;
	show.remove(id);
	result = result && !(show.findDrone(id));//checks if the drone has been removed
	
	
	return result;
}
bool Tester::testRemoveLight(Show& show, int num, int left) {
	bool result = true;
	result = result && (show.countDrones(RED) + show.countDrones(GREEN) + show.countDrones(BLUE)) == num;//counts original num of drones
	cout << result << " ";
	show.removeLightOff();//removes
	result = result && (show.countDrones(RED) + show.countDrones(GREEN) + show.countDrones(BLUE)) == left;//counts expected left amount
	cout << result << " ";
	result = result && show.m_root->getState() != LIGHTOFF;
	result = result && !(show.findDrone(37218));//makes sure they aren't found
	result = result && !(show.findDrone(11283));
	result = result && !(show.findDrone(99843));
	return result;
}
bool Tester::testFindDrone(Show& show, int id) {
	bool result = true;
	result = result && show.findDrone(id);//checks if the ID can or cannot be found
	return result;
}
bool Tester::testCountDrone(Show& show, int num) {
	bool result = true;
	int totalDrones = show.countDrones(RED) + show.countDrones(BLUE) + show.countDrones(GREEN);//total drone count
	result = result && totalDrones == num;//checks if the num is equal to that
	return result;
}



int main() {
	Tester tester;
	//Testing the constructor
	{
		Show show;
		cout << "Checking to make sure constructor successfully created the empty AVL tree: Expecting 1." << endl;
		cout << tester.testConstructor(show) << endl;
	}
	cout << endl;
	//Testing overloaded Assignment
	{
		Show show;
		/*Drone* drone1 = new Drone(22323, RED, LIGHTON);
		Drone* drone2 = new Drone(37218, GREEN, LIGHTOFF);
		Drone* drone3 = new Drone(11283, BLUE, LIGHTOFF);
		Drone* drone4 = new Drone(12987, RED, LIGHTON);
		Drone* drone5 = new Drone(99843, BLUE, LIGHTOFF);*/
		Drone drone1(22323, RED, LIGHTON);
		Drone drone2(37218, GREEN, LIGHTOFF);
		Drone drone3(11283, BLUE, LIGHTOFF);
		Drone drone4(12987, RED, LIGHTON);
		Drone drone5(99843, BLUE, LIGHTOFF);
		show.insert(drone1);
		show.insert(drone2);
		show.insert(drone3);
		show.insert(drone4);
		show.insert(drone5);

		Show show2;
		show2 = show;
		Show show3;
		Show show4;
		show3 = show4;

		show.dumpTree(); cout << endl;
		show2.dumpTree(); cout << endl;

		cout << "Testing the overloaded assignment operator. Normal case, then error case. Expected 1 1 1 1 and then 0 0 0 0." << endl;
		tester.testOverloadedAssignment(show, show2);
		tester.testOverloadedAssignment(show3, show4); 


	}
	cout << endl;
	//testing insert
	{
		Show show;
		cout << "Checking to make sure insert successfully denies or creates Drones." << endl;
		cout << "Checking error case for insert. Expected 0 0 1 1 1. (The last three confirm duplicates cannot exist)" << endl;
		/*Drone* error1 = new Drone(10);
		Drone* error2 = new Drone(999999);
		Drone* succ1 = new Drone(10005);
		Drone* dupe1 = new Drone(10005);
		*/
		Drone error1(10);
		Drone error2(999999);
		Drone succ1(10005);
		Drone dupe1(10005);
		show.insert(error1);
		cout << tester.testInsert(show, 10) << " ";
		show.insert(error2);
		cout << tester.testInsert(show, 999999) << " ";
		show.insert(succ1);
		cout << tester.testInsert(show, 10005) << " ";
		show.insert(dupe1);
		cout << tester.testInsert(show, 10005) << " ";
		cout << tester.testDuplicate(show) << endl;
		
		Show show2;
		cout << "Checking edge cases for insert. Expect 0 0 1 1." << endl;
		/*Drone* overEdge1 = new Drone(10000);
		Drone* overEdge2 = new Drone(99999);
		Drone* underEdge1 = new Drone(10001);
		Drone* underEdge2 = new Drone(99998);
		*/
		Drone overEdge1(10000);
		Drone overEdge2(99999);
		Drone underEdge1(10001);
		Drone underEdge2(99998);
		
		show2.insert(overEdge1);
		cout << tester.testInsert(show2, 10000) << " ";
		show2.insert(overEdge2);
		cout << tester.testInsert(show2, 99999) << " ";
		show2.insert(underEdge1);
		cout << tester.testInsert(show2, 10001) << " ";
		show2.insert(underEdge2);
		cout << tester.testInsert(show2, 99998) << endl;

		Show show3;
		cout << "Checking normal cases for insert. Expected 1 1 1 1 1." << endl;
		int id = 10003;
		for (int i = 0; i < 5; i++) {
			id = id + 5;
			Drone temp(id);
			show3.insert(temp);
			cout << tester.testInsert(show3, id) << " ";
		}

		Show show4;
		/*Drone* d1 = new Drone(50000);
		Drone* d2 = new Drone(20000);
		Drone* d3 = new Drone(80000);
		Drone* d4 = new Drone(15000);*/
		Drone d1(50000);
		Drone d2(20000);
		Drone d3(80000);
		Drone d4(15000);

		show4.insert(d1);
		show4.insert(d2);
		show4.insert(d3);
		show4.insert(d4);
		
		cout << endl;
		cout << "Testing to make sure the tree is still balanced. Expected 1." << endl;
		cout << tester.testBalance(show4) << endl;
		

	}
	cout << endl;
	//testing clear
	{
		Show show;
		cout << "Testing the clear function. Expected 1 with m_root == nullptr:" << endl;
		for (int i = 0; i < 8; i++) {
			int random = 10000 + (rand() % 99999);
			Drone temp(random);
			show.insert(temp);
		}
		cout << tester.testClear(show) << endl;
	}
	cout << endl;
	//testing remove
	{
		Show show;
		/*Drone* drone1 = new Drone(22323, RED, LIGHTON);
		Drone* drone2 = new Drone(37218, GREEN, LIGHTOFF);
		Drone* drone3 = new Drone(11283, BLUE, LIGHTOFF);
		Drone* drone4 = new Drone(12987, RED, LIGHTON);
		Drone* drone5 = new Drone(99843, BLUE, LIGHTOFF);*/
		Drone drone1(22323, RED, LIGHTON);
		Drone drone2(37218, GREEN, LIGHTOFF);
		Drone drone3(11283, BLUE, LIGHTOFF);
		Drone drone4(12987, RED, LIGHTON);
		Drone drone5(99843, BLUE, LIGHTOFF);

		show.insert(drone1);
		show.insert(drone2);
		show.insert(drone3);
		show.insert(drone4);
		show.insert(drone5);
		cout << "Testing remove function. Normal cases then error cases. Expected 1 1 1." << endl;
		cout << tester.testRemove(show, 37218) << " ";
		cout << tester.testRemove(show, 99843) << " ";
		cout << tester.testRemove(show, 11283) << endl;
		cout << "Testing error cases. Expected 1 without crash." << endl;
		cout << tester.testRemove(show, 28238) << endl;
		Drone drone6(10999);
		show.insert(drone6);
		cout << "Testing to make sure tree is still balanced. Expected 1" << endl;
		cout << tester.testBalance(show) << endl;


	}
	cout << endl;
	//testing remove light
	{
		Show show;
		cout << "Testing the remove Light Off function. Expecting 1 1 1." << endl;
		/*Drone* drone1 = new Drone(22323, RED, LIGHTON);
		Drone* drone2 = new Drone(37218, GREEN, LIGHTOFF);
		Drone* drone3 = new Drone(11283, BLUE, LIGHTOFF);
		Drone* drone4 = new Drone(12987, RED, LIGHTON);
		Drone* drone5 = new Drone(99843, BLUE, LIGHTOFF);*/
		Drone drone1(22323, RED, LIGHTON);
		Drone drone2(37218, GREEN, LIGHTOFF);
		Drone drone3(11283, BLUE, LIGHTOFF);
		Drone drone4(12987, RED, LIGHTON);
		Drone drone5(99843, BLUE, LIGHTOFF);

		show.insert(drone1);
		show.insert(drone2);
		show.insert(drone3);
		show.insert(drone4);
		show.insert(drone5);
		cout << tester.testRemoveLight(show, 5, 2) << endl;
	}
	cout << endl;
	//testing find drone
	{
		Show show;
		cout << "Testing the find drone function. Normal case, then error case. Expecting 1 0:" << endl;
		Drone star(33333);
		for (int i = 0; i < 3; i++) {
			int random = 10000 + (rand() % 99999);
			Drone temp(random);
			show.insert(temp);
		}
		show.insert(star);
		cout << tester.testFindDrone(show, 33333) << " " << tester.testFindDrone(show, 1) << endl;

	}
	cout << endl;
	//testing count drone
	{
		Show show;
		cout << "Testing the count drone function. Expected 1." << endl;
		for (int i = 0; i < 10; i++) {
			int random = 10000 + (rand() % 99999);
			Drone temp(random);
			show.insert(temp);
		}
		cout << tester.testCountDrone(show, 10) << endl;
	}
	cout << endl;

	return 0;
}
