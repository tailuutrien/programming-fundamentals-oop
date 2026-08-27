/*
 * Ho Chi Minh City University of Technology
 * Faculty of Computer Science and Engineering
 * Initial code for Assignment 2
 * Programming Fundamentals Spring 2025
 * Date: 02.02.2025
 */

// The library here is concretely set, students are not allowed to include any other libraries.
#ifndef _H_HCM_CAMPAIGN_H_
#define _H_HCM_CAMPAIGN_H_

#include "main.h"

////////////////////////////////////////////////////////////////////////
/// STUDENT'S ANSWER BEGINS HERE
/// Complete the following functions
/// DO NOT modify any parameters in the functions.
////////////////////////////////////////////////////////////////////////

// Forward declaration
class Unit;
class UnitList;
class Army;
class TerrainElement;

class Vehicle;
class Infantry;

class LiberationArmy;
class ARVN;

class Position;

class Road;
class Mountain;
class River;
class Urban;
class Fortification;
class SpecialZone;

class BattleField;

class HCMCampaign;
class Configuration;

class specialNumber;
class Distance;

enum VehicleType
{
    TRUCK,
    MORTAR,
    ANTIAIRCRAFT,
    ARMOREDCAR,
    APC,
    ARTILLERY,
    TANK
};
enum InfantryType
{
    SNIPER,
    ANTIAIRCRAFTSQUAD,
    MORTARSQUAD,
    ENGINEER,
    SPECIALFORCES,
    REGULARINFANTRY
};

const int primeNumber[] = {3,5,7};
const int numberOfPrime = 3;

const string VehicleTypeStr[] = {"TRUCK", "MORTAR", "ANTIAIRCRAFT"
                                , "ARMOREDCAR", "APC", "ARTILLERY", "TANK"};
const int NumberVehicle = 7;

const string InfantryTypeStr[] = {"SNIPER", "ANTIAIRCRAFTSQUAD", "MORTARSQUAD"
                                , "ENGINEER", "SPECIALFORCES", "REGULARINFANTRY"};
const int NumberInfantry = 6;

class Position {
private:
    int r, c;

public:
    Position(int r = 0, int c = 0);

    Position(const string &str_pos);

    int getRow() const;

    int getCol() const;

    void setRow(int r);

    void setCol(int c);

    string str() const;
};

class Unit {
protected:
    int quantity, weight;
    Position pos;

    //New variable
    int attackScore;

public:
    Unit(int quantity, int weight, const Position pos);
        
    virtual ~Unit();
    
    virtual int getAttackScore() = 0;
    
    Position getCurrentPosition() const;
    
    virtual string str() const = 0;
    
    //New method
    virtual string getType() const = 0;

    int increaseQuantity(int quantity);

    int getQuantity() const;
    int getWeight() const;

    void setQuantity(int quantity);
    void setWeight(int weight);
    void setPos(Position pos);

    void scaleWeight(int percentage);

    void scaleQuantity(int percentage);

    void increaseQuantityToNextFibonanci();
    void setAttackScore(int attackScore);
    int getAttackScore(bool isChanged) const;
};

class Vehicle : public Unit {
private:
    VehicleType vehicleType;
public:
    Vehicle(int quantity, int weight, const Position pos, VehicleType vehicleType);
    
    int getAttackScore() override;
    
    string str() const override;
    
    string getType() const override;
    
    VehicleType getVehicleType() const;
};

class Infantry : public Unit {
private:
    InfantryType infantryType;

    bool isPerfectSquare(int x);

    int personalNumber(int x);

public:
    Infantry(int quantity, int weight, const Position pos, InfantryType InfantryType);

    int getAttackScore() override;
    
    string str() const override;
    
    string getType() const override;
    
    InfantryType getInfantryType() const;
};

struct Node {
    Unit *unit;
    Node *next;

    Node(Unit *unit = nullptr, Node *next = nullptr) 
        : unit(unit), next(next) {}
};

class UnitList {
private:
    int capacity;
    // TODO
    Node *head;
    int vehicleCount;
    int infantryCount;

    bool isSpecialNumber(int x);

    bool inCapacity(int vehicleCount, int infantryCount);
public:
    UnitList(int LF, int EXP);
        
    bool insert(Unit *unit); // return true if insert successfully

    bool isContain(VehicleType vehicleType); // return true if it exists

    bool isContain(InfantryType infantryType); // return true if it exists

    string str() const;

    int getSizeOfUnitList() const;

    int getVehicleCount() const;
    
    int getInfantryCount() const;

    void deleteSatisCombination(vector<Node*> deleteCombination, bool isInfantry);

    Node* getHead() const;

    void deleteAllUnits(bool isInfantry);

    void deleteUnit(Node *unitNode);

    Unit *getUnitOfList(Node *unitNode) const;

    int getCapacity() const {
        return this->capacity;
    }
};

class Army {
protected:
    int LF, EXP; // LF [0, 1000] ; EXP [0, 500]
    string name;
    UnitList *unitList;
    BattleField *battleField;

    void findBestCombination(vector<Node*> &unit, int target, vector<Node*> &bestCombination);
    
public:
    Army(Unit** unitArray, int size, string name, BattleField *battleField);

    virtual ~Army() = default;
    
    virtual void fight(Army *enemy, bool defense = false) = 0;
    
    virtual string str() const = 0;
    
    virtual string getName() const = 0;
    
    UnitList *getUnitList() const;

    int getLF() const;

    int getEXP() const;

    void updateEXPandLF();

    void setEXP(int EXP);
    void setLF(int LF);
};

class LiberationArmy : public Army {
public:
    LiberationArmy(Unit** unitArray, int size, string name, BattleField *battleField);

    void fight(Army *enemy, bool defense = false) override;

    string str() const override;

    string getName() const override;
};

class ARVN : public Army {
public:
    ARVN(Unit** unitArray, int size, string name, BattleField *battleField);

    void fight(Army *enemy, bool defense = false) override;

    string str() const override;

    string getName() const override;
};

class TerrainElement {
protected:
    Position pos;

    double getDistance(const Position& pos1, const Position& pos2);
public:
    TerrainElement(Position pos);

    virtual ~TerrainElement() = default;

    virtual void getEffect(Army *army) = 0;
};

class Road : public TerrainElement {
public:
    Road(Position pos);

    // No effect
    void getEffect(Army *army) override {
        return;
    }
};

class Mountain : public TerrainElement {
public:
    Mountain(Position pos);
            
    void getEffect(Army *army) override;
};

class River : public TerrainElement {
public:
    River(Position pos);

    void getEffect(Army *army) override;
};

class Urban : public TerrainElement {
public:
    Urban(Position pos);

    void getEffect(Army *army) override;
};

class Fortification : public TerrainElement {
public:
    Fortification(Position pos);

    void getEffect(Army *army) override;  
};

class SpecialZone : public TerrainElement {
public:
    SpecialZone(Position pos);

    void getEffect(Army *army) override;
};

class BattleField {
private:
    int n_rows, n_cols;
    // TODO
    TerrainElement ***terrain;
public:
    BattleField(int n_rows, int n_cols, vector<Position *> arrayForest,
                vector<Position *> arrayRiver, vector<Position *> arrayFortification,
                vector<Position *> arrayUrban, vector<Position *> arraySpecialZone);

    ~BattleField();

    string str() const;

    void getEffectOfBattleField(Army* army);

    TerrainElement* getElement(int r, int c) const;
};

class Configuration {
private:
    int num_rows, num_cols;
    vector<Position *> arrayForest, arrayRiver, arrayFortification, arrayUrban, arraySpecialZone;
    Unit **liberationUnits, **ARVNUnits;
    int eventCode;

    void parseArray(const string &line, vector<Position *> &array);
    
    void parseUnitList(const string& line);
public:
    Configuration(const string &filepath);

    ~Configuration();

    string str() const;

    int getNumRows();

    int getNumCols();

    vector<Position *> getArrayForest();

    vector<Position *> getArrayRiver();

    vector<Position *> getArrayFortification();

    vector<Position *> getArrayUrban();

    vector<Position *> getArraySpecialZone();

    int getSizeOfLibUnits() const;
    int getSizeOfArUnits() const;

    Unit** getLibUnitList() const;
    Unit** getArUnitList() const;

    int getEventCode() const;
};

class HCMCampaign {
private:
    Configuration *config;
    BattleField *battleField;
    LiberationArmy *liberationArmy;
    ARVN *arvn;

public:
    HCMCampaign(const string& config_file_path);

    void run();
    string printResult() const;
};

#endif




