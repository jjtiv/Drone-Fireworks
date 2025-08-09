// UMBC - CMSC 341 - Spring 2023 - Proj2
#include "show.h"
Show::Show() {
    m_root = nullptr;
}
Show::~Show() {
    //Clear function is just destructor.
    clear();
}
void Show::insert(const Drone& aDrone) {
    //Checks to make sure drone to be inserted fits criteria
    if (aDrone.getID() > MINID && aDrone.getID() < MAXID) {
        //assigns new m_root
        m_root = insertHelper(aDrone, m_root);
        //balances entire tree
        m_root = balance(m_root);
        //updates height of the root
        update_h(m_root);
    }
    else {
        //returns nothing if drone cannot insert
        return;
    }
    
}

Drone* Show::insertHelper(const Drone& aDrone, Drone* startD) {
    //checks if current Drone is nullptr
    if (startD == nullptr) {
        //makes new Drone and deep copies information from drone to be inserted
        startD = new Drone();
        startD->setID(aDrone.getID());
        startD->setHeight(0);
        startD->setState(aDrone.getState());
        startD->setType(aDrone.getType());
        startD->setLeft(nullptr);
        startD->setRight(nullptr);

    }
    else if (aDrone.getID() == startD->getID()) {//checks if the ID matches a drone that already exists
        return startD;
    }
    else if (aDrone.getID() < startD->getID()) {//checks if drone to add is less and recalls function to iterate
        startD->setLeft(insertHelper(aDrone, startD->getLeft()));
    }
    else {////checks if drone to add is more and recalls function to iterate
        startD->setRight(insertHelper(aDrone, startD->getRight()));
    }
    if (startD != nullptr) {//checks to make sure we update non-nullptr nodes
        update_h(startD);
    }
    return startD;
}
Drone* Show::balance(Drone* startD) {
    if (startD == nullptr) {//checks if the node is nullptr, can't update NULL
        return nullptr;
    }
    update_h(startD);//updates height of node
    if (find_balance(startD) > 1) {//checks if the BF is greater than 1
        if (find_balance(startD->getLeft()) < 0){//checks for double rotation
            startD->setLeft(LRotate(startD->getLeft()));//applies
        }
        return RRotate(startD);//applies
    }
    if (find_balance(startD) < -1) {//checks BF factor to be less than -1
        if (find_balance(startD->getRight()) > 0) {//checks if needs double rotation
            startD->setRight(RRotate(startD->getRight()));//applies
        }
        return LRotate(startD);//applies
    }
    return startD;
}

int Show::find_balance(Drone* startD) {
    int balance_factor = 0;
    if (startD == nullptr) {//NUllptr has a height of 0
        balance_factor = 0;
    }
    else {
        if (startD->getRight() == nullptr && startD->getLeft() == nullptr) {//checking for nullptr error handling
            balance_factor = 0;
        }
        else if (startD->getRight() == nullptr) {//takes one side if one node is nullptr
            balance_factor = startD->getLeft()->getHeight() + 1;
        }
        else if (startD->getLeft() == nullptr) {
            balance_factor = startD->getRight()->getHeight() + 1;
        }
        else {
            balance_factor = startD->getLeft()->getHeight() - startD->getRight()->getHeight();//true BF if both nodes are not nullptr
        }
    }
    return balance_factor;
}

Drone* Show::LRotate(Drone* startD) {
    Drone* temp = startD->getRight();//creates temp node of right
    if (temp == nullptr) {//checks for nullptr errors
        return startD;
    }
    startD->setRight(temp->getLeft());//sets the old node to new copy
    temp->setLeft(startD);//sets the new copy's pointers
    update_h(temp);//updates height of both new and old
    update_h(startD);
    return temp;
    

}

Drone* Show::RRotate(Drone* startD) {
    Drone* temp = startD->getLeft();//same stuff as LRotate, refer to comments at lines 97-109
    if (temp == nullptr) {
        return startD;
    }
    startD->setLeft(temp->getRight());
    temp->setRight(startD);
    update_h(temp);
    update_h(startD);
    return temp;
    
}

void Show::update_h(Drone* startD) {
    int new_height = 0;//temp vars to keep track of everything
    int left_height = 0;
    int right_height = 0;
    if (startD == nullptr) {//nullptr error handling
        return;
    }
    if (startD->getLeft() != nullptr) {//makes sure it isn't updating height of nullptr
        left_height = startD->getLeft()->getHeight();
    }
    else {
        left_height = 0;//null height is 0
    }

    if (startD->getRight() != nullptr) {//makes sure it isn't updating height of nullptr
        right_height = startD->getRight()->getHeight();
    }
    else {
        right_height = 0;//null height is 0
    }
    if (left_height >= right_height) {//new height if equal or left is more
        new_height = left_height + 1;
    }
    else {
        new_height = right_height + 1;//new height if right is more
    }
    startD->setHeight(new_height);//sets it
}

void Show::clear(){
    if (m_root == nullptr) {//checks to make sure tree is full
        return;
    }
    clearHelper(m_root);//calls helper
    m_root = nullptr;//makes sure everything is free'd
    
}

void Show::clearHelper(Drone* startD) {
    if (startD != nullptr) {//checks to make sure not nullptr
        clearHelper(startD->getLeft());//calls recursively to get all nodes
        clearHelper(startD->getRight());
        delete startD;
        startD = nullptr;//DELETES EVERYTHING
    }
    
}

void Show::remove(int id){//pretty much inverse insert
    m_root = removeHelper(id, m_root);//calls helper to remove an id
    m_root = balance(m_root);//rebalances
    update_h(m_root);//updates height
}

Drone* Show::removeHelper(int id, Drone* startD) {
    if (startD == nullptr) {//checks to make sure node isnt empty
        return nullptr;
    }
    else if(id < startD->getID()) {//finds correct ID and recalls until so
        startD->setLeft(removeHelper(id, startD->getLeft()));
    }
    else if (id > startD->getID()) {
        startD->setRight(removeHelper(id, startD->getRight()));
    }
    else if (id == startD->getID()) {//ID is found
        if (startD->getLeft() != nullptr && startD->getRight() != nullptr) {//Case if node to remove has 2 children
            Drone* temp = findMin(startD->getRight());
            startD->setID(temp->getID());
            startD->setRight(removeHelper(temp->getID(), startD->getRight()));
        }else {//case if node to remove has 1 or 0 children
            Drone* temp = startD;
            if (startD->getLeft() == nullptr) {
                startD = startD->getRight();
            }
            else {
                startD = startD->getLeft();
            }
            delete temp;//deletes the node
        }
    }
    else {
        return startD;
    }
    if (startD != nullptr) {
        update_h(startD);//updates height :)
    }
    return startD;

}

Drone* Show::findMin(Drone* startD) {
    Drone* temp = nullptr;
    if (startD->getLeft() != nullptr) {
        temp = findMin(startD->getLeft());//keeps calling until it finds lowest val
    }
    return temp;
}

void Show::dumpTree() const {dump(m_root);}
void Show::dump(Drone* aDrone) const{
    if (aDrone != nullptr){
        cout << "(";
        dump(aDrone->m_left);//first visit the left child
        cout << aDrone->m_id << ":" << aDrone->m_height;//second visit the node itself
        dump(aDrone->m_right);//third visit the right child
        cout << ")";
    }
}
void Show::listDrones() const {
    listDronesHelper(m_root);//helper to pass in m_root
}

void Show::listDronesHelper(Drone* startD) const{
    if (startD != nullptr) {
        listDronesHelper(startD->getLeft());//just like clear but instead of delete we print
        cout << startD->getID() << ":" << startD->getStateStr() << ":" << startD->getTypeStr() << endl;//putting this here allows to print lowest to highest without checking ID
        listDronesHelper(startD->getRight());
    }
}

bool Show::setState(int id, STATE state){
    return setStateHelper(id, state, m_root);//helper
}

bool Show::setStateHelper(int id, STATE state, Drone* startD) {
    bool success = false;//returns this if it actually works
    if (id < startD->getID()) {//finds the correct id
        success = setStateHelper(id, state, startD->getLeft());
        return success;
    }
    else if (id > startD->getID()) {
        success = setStateHelper(id, state, startD->getRight());
        return success;
    }
    else if(id == startD->getID()) {//ID is found
        startD->m_state = state;//literally just sets the variables
        success = true;
        return success;
    }
    else {
        success = false;
        return success;
    }
    return success;
}

void Show::removeLightOff(){
    removeLightOffHelper(m_root);//calls helper
    if (m_root->getLeft() == nullptr && m_root->getRight() == nullptr && m_root != nullptr) {//checks to make sure m_root doesnt need deleted
        delete m_root;
        m_root = nullptr;
    }
}

void Show::removeLightOffHelper(Drone* startD) {
    if (startD != nullptr) {//iterates over every node
        removeLightOffHelper(startD->getLeft());
        removeLightOffHelper(startD->getRight());
        if (startD->getState() == LIGHTOFF) {
            remove(startD->getID());//literally just calls remove if it is LIGHTOFF
        }
    }
}

bool Show::findDrone(int id) const {
    return findDroneHelper(id, m_root);//helper
}

bool Show::findDroneHelper(int id, Drone* startD) const{
    bool success = false;
    if (startD == nullptr) {//checks to make sure list isn't empty
        return false;
    }
    if (id < startD->getID()) {
        success = findDroneHelper(id, startD->getLeft());//recalls if node isnt found
    }
    else if (id > startD->getID()) {
        success = findDroneHelper(id, startD->getRight());
    }
    else if (id == startD->getID()) {//node found
        success = true;
        return success;//returns
    }
    else {
        success = false;
        return success;
    }

    return success;
}

const Show & Show::operator=(const Show & rhs){
    if (this != &rhs) {//checks for reassignment
        if (m_root != nullptr) {//checks to make sure new list is empty
            clear();
        }
        if (rhs.m_root == nullptr) {//checks to make sure old list is not empty
            m_root = nullptr;
        }
        else {
            m_root = assignHelper(rhs.m_root);//pretty much the insert function, but I had to rewrite it
            m_root = balance(m_root);
            update_h(m_root);
        }
    }
    return *this;
}

Drone* Show::assignHelper(Drone* startD){
    if (startD == nullptr) {//checks if empty
        return nullptr;
    }
    else {
        Drone* temp = new Drone(startD->getID(), startD->getType(), startD->getState());//new deep copied drone of old list
        temp->setLeft(assignHelper(startD->getLeft()));//continues to call
        temp->setRight(assignHelper(startD->getRight()));
        update_h(temp);//updates height of each added drone
        return temp;
    }

}

int Show::countDrones(LIGHTCOLOR aColor) const{
    return countDronesHelper(aColor, m_root);//helper
}

int Show::countDronesHelper(LIGHTCOLOR aColor, Drone* startD) const {
    int count = 0;
    if (startD != nullptr) {//while not empty, interates over everything
        count += countDronesHelper(aColor, startD->getLeft());
        count += countDronesHelper(aColor, startD->getRight());
        if (startD->getType() == aColor) {
            return count + 1;//adds 1 everytime target color is found.
        }
    }
    return count;
}

