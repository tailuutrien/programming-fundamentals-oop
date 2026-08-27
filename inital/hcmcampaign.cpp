#include "hcmcampaign.h"

////////////////////////////////////////////////////////////////////////
/// STUDENT'S ANSWER BEGINS HERE
////////////////////////////////////////////////////////////////////////

//====================================== Class Unit ======================================
Unit::Unit(int quantity, int weight, const Position pos) 
    : quantity(quantity), weight(weight), pos(pos) {}

Unit::~Unit() = default;

Position Unit::getCurrentPosition() const {
    return this->pos;
}

int Unit::increaseQuantity(int quantity) {
    this->quantity += quantity;
    return this->quantity;
}

int Unit::getQuantity() const {
    return this->quantity;
}

void Unit::setQuantity(int quantity) {
    this->quantity = quantity;
}

void Unit::setWeight(int weight) {
    this->weight = weight;
}

int Unit::getWeight() const {
    return this->weight;
}

void Unit::setPos(Position pos) {
    this->pos = pos;
}

void Unit::scaleWeight(int percentage) {
    this->weight = ceil(this->weight + this->weight * 1.0 * percentage / 100);
}

void Unit::scaleQuantity(int percentage) {
    this->quantity = ceil(this->quantity + this->quantity * 1.0 * percentage / 100);
}

void Unit::increaseQuantityToNextFibonanci() {
    int F_n = 0;
    int F_n_1 = 1;
    int F_n_2 = F_n + F_n_1;
    while (F_n_2 < this->quantity) {
        F_n = F_n_1;
        F_n_1 = F_n_2;
        F_n_2 = F_n + F_n_1;
    }
    this->quantity = F_n_2;
}

void Unit::setAttackScore(int attackScore) {
    this->attackScore = attackScore;
}

int Unit::getAttackScore(bool isChanged) const {
    return this->attackScore;
}

//====================================== Class Vehicle ======================================
Vehicle::Vehicle(int quantity, int weight, const Position pos, VehicleType vehicleType)
    : Unit(quantity, weight, pos), vehicleType(vehicleType) {}

int Vehicle::getAttackScore() {
    this->attackScore = ceil((vehicleType * 304 + quantity * weight) * 1.0 / 30);
    return this->attackScore;
}

string Vehicle::str() const {
    return "Vehicle[vehicleType=" + VehicleTypeStr[vehicleType] + ",quantity=" + to_string(quantity) 
            + ",weight=" + to_string(weight) + ",position=" + pos.str() + "]";
}

string Vehicle::getType() const {
    return "Vehicle";
}

VehicleType Vehicle::getVehicleType() const {
    return (vehicleType);
}

//====================================== Class Infantry ======================================
bool Infantry::isPerfectSquare(int x) {
    int s = sqrt(x);
    return (s * s == x); 
}

int Infantry::personalNumber(int x) {
    int sum = 1 + 9 + 7 + 5;
    
again:
    while (x > 0) {
        sum += x % 10;
        x /= 10;
    }
    x = sum;
    sum = 0;
    if (x > 9) goto again;
    return x;
}

Infantry::Infantry(int quantity, int weight, const Position pos, InfantryType infantryType)
    : Unit(quantity, weight, pos), infantryType(infantryType) {}

int Infantry::getAttackScore() {
    int score = infantryType * 56 + quantity * weight;

    if (infantryType == SPECIALFORCES && isPerfectSquare(weight)) {
        score += 75;
    }

    if (personalNumber(score) > 7) {
        quantity = static_cast<int>(ceil(quantity * 120.0 / 100));
        this->quantity = quantity;
    } else if (personalNumber(score) < 3) {
        quantity = static_cast<int>(ceil(quantity * 90.0 / 100));
        this->quantity = quantity;
    }

    score = infantryType * 56 + quantity * weight;
    this->attackScore = score;
    return this->attackScore;
}

string Infantry::str() const {
    return "Infantry[infantryType=" + InfantryTypeStr[infantryType] + ",quantity=" + to_string(quantity) 
            + ",weight=" + to_string(weight) + ",position=" + pos.str() + "]";
}

string Infantry::getType() const {
    return "Infantry";
}

InfantryType Infantry::getInfantryType() const {
    return infantryType;
}

//====================================== Class Position ======================================
Position::Position(int r, int c) : r(r), c(c) {}

Position::Position(const string &str_pos) {
    stringstream ss(str_pos);
    char ignore;
    ss >> ignore >> this->r >> ignore >> this->c;
}

int Position::getRow() const {
    return this->r;
}

int Position::getCol() const {
    return this->c;
}

void Position::setRow(int r) {
    this->r = r;
}

void Position::setCol(int c) {
    this->c = c;
}

string Position::str() const {
    return "(" + to_string(r) + "," + to_string(c) + ")";
}

//====================================== Class Configuration ======================================
const int CONFIGURAITON_ROWS = 9;

void Configuration::parseArray(const string &line, vector<Position *> &array) {
    stringstream ss(line);
    char ignore;
    int x, y;
    ss >> ignore; // ignore [
    while (ss >> ignore >> x >> ignore >> y >> ignore) { // pass value like (1,2)
        array.push_back(new Position(x,y));
        ss >> ignore; // ignore ' , '
    }
}

int const MAX_UNIT_CAPACITY = 12;
void Configuration::parseUnitList(const string& line) {
    int quantity, weight;
    int r, c;
    vector<char> unitType;
    char ignore;
    int armyBelongs;
    this->liberationUnits = new Unit*[MAX_UNIT_CAPACITY];
    this->ARVNUnits = new Unit*[MAX_UNIT_CAPACITY];

    for (int i = 0; i < MAX_UNIT_CAPACITY; i++) {
        this->liberationUnits[i] = nullptr;
        this->ARVNUnits[i] = nullptr;
    }

    int libUnitCount = 0;
    int ARVNUnitCount = 0;
    for (int i = 0; i < line.length(); i++) {
        if (line[i] == '(') {
            string unitType_str(unitType.begin(), unitType.end());
            stringstream inf(line.substr(i + 1));
            inf >> quantity >> ignore >> weight >> ignore >> ignore >> r
                >> ignore >> c >> ignore >> ignore >> armyBelongs >> ignore >> ignore;
            
            if (!armyBelongs) {
                bool isVehicle = false;
                for (int j = 0; j < NumberVehicle; j++) {
                    if (unitType_str == VehicleTypeStr[j]) {
                        this->liberationUnits[libUnitCount++] = new Vehicle(quantity, weight, Position(r, c), static_cast<VehicleType>(j));
                        isVehicle = true;
                        break;
                    }
                }
                if (!isVehicle) {
                    for (int j = 0; j < NumberInfantry; j++) {
                        if (unitType_str == InfantryTypeStr[j]) {
                            this->liberationUnits[libUnitCount++] = new Infantry(quantity, weight, Position(r, c), static_cast<InfantryType>(j));
                            break;
                        }
                    }
                }
            } else {
                bool isVehicle = false;
                for (int j = 0; j < NumberVehicle; j++) {
                    if (unitType_str == VehicleTypeStr[j]) {
                        this->ARVNUnits[ARVNUnitCount++] = new Vehicle(quantity, weight, Position(r, c), static_cast<VehicleType>(j));
                        isVehicle = true;
                        break;
                    }
                }
                if (!isVehicle) {
                    for (int j = 0; j < NumberInfantry; j++) {
                        if (unitType_str == InfantryTypeStr[j]) {
                            this->ARVNUnits[ARVNUnitCount++] = new Infantry(quantity, weight, Position(r, c), static_cast<InfantryType>(j));
                            break;
                        }
                    }
                }
            }

            
            i = line.find(")", line.find(")", i) + 1) + 1;
            unitType.clear();
            continue;
        }
        unitType.push_back(line[i]);
    }
}

Configuration::Configuration(const string &filepath) {
    ifstream file(filepath);
    string line;
    while (getline(file, line)) {
        if (line.find("NUM_ROWS=") == 0) {
            num_rows = stoi(line.substr(line.find('=') + 1));
        } else if (line.find("NUM_COLS=") == 0) {
            num_cols = stoi(line.substr(line.find('=') + 1));
        } else if (line.find("ARRAY_FOREST=") == 0) {
            parseArray(line.substr(line.find('=') + 1), arrayForest);
        } else if (line.find("ARRAY_RIVER=") == 0) {
            parseArray(line.substr(line.find('=') + 1), arrayRiver);
        } else if (line.find("ARRAY_FORTIFICATION=") == 0) {
            parseArray(line.substr(line.find('=') + 1), arrayFortification);
        } else if (line.find("ARRAY_URBAN=") == 0) {
            parseArray(line.substr(line.find('=') + 1), arrayUrban);
        } else if (line.find("ARRAY_SPECIAL_ZONE=") == 0) {
            parseArray(line.substr(line.find('=') + 1), arraySpecialZone);
        } else if (line.find("UNIT_LIST=") == 0) {
            parseUnitList(line.substr(line.find('=') + 2));
        } else if (line.find("EVENT_CODE=") == 0) {
            eventCode = stoi(line.substr(line.find('=') + 1));
            if (eventCode > 99) eventCode %= 100;
            if (eventCode < 0) eventCode = 0;
        }
    }
}

Configuration::~Configuration() {
    for (auto pos : arrayForest) {
        delete pos;
    }
    for (auto pos : arrayRiver) {
        delete pos;
    }
    for (auto pos : arrayFortification) {
        delete pos;
    }
    for (auto pos : arrayUrban) {
        delete pos;
    }
    for (auto pos : arraySpecialZone) {
        delete pos;
    }

    for (int i = 0; i < MAX_UNIT_CAPACITY; i++) {
        delete liberationUnits[i];
        delete ARVNUnits[i];
    }
    delete[] liberationUnits;
    delete[] ARVNUnits;
}

string Configuration::str() const {
    string result;
    result = "[num_rows=" + to_string(num_rows) + ",num_cols=" + to_string(num_cols) 
            + ",arrayForest=[";
    
    result += arrayForest[0]->str();
    for (int i = 1; i < arrayForest.size(); i++) {
        result += "," + arrayForest[i]->str();
    }


    result += "],arrayRiver=[";
    result += arrayRiver[0]->str();
    for (int i = 1; i < arrayRiver.size(); i++) {
        result += "," + arrayRiver[i]->str();
    }

    result += "],arrayFortification=[";
    result += arrayFortification[0]->str();
    for (int i = 1; i < arrayFortification.size(); i++) {
        result += "," + arrayFortification[i]->str();
    }

    result += "],arrayUrban=[";
    result += arrayUrban[0]->str();
    for (int i = 1; i < arrayUrban.size(); i++) {
        result += "," + arrayUrban[i]->str();
    }

    result += "],arraySpecialZone=[";
    result += arraySpecialZone[0]->str();
    for (int i = 1; i < arraySpecialZone.size(); i++) {
        result += "," + arraySpecialZone[i]->str();
    }

    result += "],liberationUnits=[";
    result += liberationUnits[0]->str();
    for (int i = 1; i < MAX_UNIT_CAPACITY; i++) {
        if (liberationUnits[i] == nullptr) break;
        result += "," + liberationUnits[i]->str();
    }

    result += "],ARVNUnits=[";
    result += ARVNUnits[0]->str();
    for (int i = 1; i < MAX_UNIT_CAPACITY; i++) {
        if (ARVNUnits[i] == nullptr) break;
        result += "," + ARVNUnits[i]->str();
    }
    result += "],eventCode=" + to_string(eventCode) + "]";
    return result;
}

int Configuration::getNumRows() {
    return num_rows;
}

int Configuration::getNumCols() {
    return num_cols;
}

vector<Position *> Configuration::getArrayForest() {
    return this->arrayForest;
}

vector<Position *> Configuration::getArrayRiver() {
    return this->arrayRiver;
}

vector<Position *> Configuration::getArrayFortification() {
    return this->arrayFortification;
}

vector<Position *> Configuration::getArrayUrban() {
    return this->arrayUrban;
}

vector<Position *> Configuration::getArraySpecialZone() {
    return this->arraySpecialZone;
}

int Configuration::getSizeOfLibUnits() const {
    int curIndex = 0;
    while (this->liberationUnits[curIndex] != nullptr) {
        curIndex++;
    }
    return curIndex;
}

int Configuration::getSizeOfArUnits() const {
    int curIndex = 0;
    while (this->ARVNUnits[curIndex] != nullptr) {
        curIndex++;
    }
    return curIndex;
}

Unit** Configuration::getLibUnitList() const {
    return this->liberationUnits;
}

Unit** Configuration::getArUnitList() const {
    return this->ARVNUnits;
}

int Configuration::getEventCode() const {
    return this->eventCode;
}

//====================================== Class UnitList ======================================
bool UnitList::isSpecialNumber(int x) {
    for (int i = 0; i < numberOfPrime; i++) {
        int j = 0;
        while (x > 0) {
            x -= pow(primeNumber[i], j);
            if (x == 0) {
                return true;
            }
            j++;
        }
    }
    return false;
}

bool UnitList::inCapacity(int vehicleCount, int infantryCount) {
    if (infantryCount + vehicleCount <=  this->capacity) return true;
    return false;
}

UnitList::UnitList(int LF, int EXP) {
    // Initialize capacity
    int S = LF + EXP;
    if (isSpecialNumber(S)) this->capacity = 12;
    else this->capacity = 8;

    this->infantryCount = 0;
    this->vehicleCount = 0;
    this->head = nullptr;
}

bool UnitList::insert(Unit *unit) {
    if (unit->getType() == "Infantry") {
        if (isContain(((Infantry*)unit)->getInfantryType())) {
            Node *temp = this->head;
            while (temp && temp->unit->getType() == "Infantry") {
                if (((Infantry*)(temp->unit))->getInfantryType() == ((Infantry*)unit)->getInfantryType()) {
                    temp->unit->setQuantity(temp->unit->getQuantity() + unit->getQuantity());
                    if (temp->unit->getWeight() < unit->getWeight()) {
                        temp->unit->setWeight(unit->getWeight());
                        temp->unit->setPos(unit->getCurrentPosition());
                    }
                    int attackScore = temp->unit->getAttackScore();
                    break;
                }
                temp = temp->next;
            }
        } else {
            if (inCapacity(this->vehicleCount, this->infantryCount + 1)) {
                this->infantryCount++;
                Node *newNode = new Node(unit, head);
                head = newNode;
            } else return false;
        }
    } else {
        if (isContain(((Vehicle*)unit)->getVehicleType())) {
            Node *temp = head;
            while (temp->unit->getType() == "Infantry") {
                temp = temp->next;
            }
            while (temp) {
                if (((Vehicle*)(temp->unit))->getVehicleType() == ((Vehicle*)unit)->getVehicleType()) {
                    temp->unit->setQuantity(temp->unit->getQuantity() + unit->getQuantity());
                    if (temp->unit->getWeight() < unit->getWeight()) {
                        temp->unit->setWeight(unit->getWeight());
                        temp->unit->setPos(unit->getCurrentPosition());
                    }
                    int attackScore = temp->unit->getAttackScore();
                    break;
                }
                temp = temp->next;
            }
        } else {
            if (inCapacity(this->vehicleCount + 1, this->infantryCount)) {
                this->vehicleCount++;
                Node *newNode = new Node(unit);
                Node *temp = head;
                if (!head) {
                    head = newNode;
                } else {
                    Node* temp = head;
                    while (temp->next) temp = temp->next;
                    temp->next = newNode;
                }
            } else return false;
        }
    }
    return true;
}

bool UnitList::isContain(VehicleType vehicleType) {
    if (!(this->head)) return false;

    Node *temp = this->head;
    while (temp && temp->unit->getType() == "Infantry") {
        temp = temp->next;
    }

    while (temp) {
        if (((Vehicle*)(temp->unit))->getVehicleType() == vehicleType) {
            return true;
        }
        temp = temp->next;
    }
    return false;
} // return true if it exists

bool UnitList::isContain(InfantryType infantryType) {
    if (!(this->head)) return false;

    Node *temp = head;
    while (temp && temp->unit->getType() == "Infantry") {
        if (((Infantry*)(temp->unit))->getInfantryType() == infantryType) return true;
        temp = temp->next;
    }
    return false;
} // return true if it exists

string UnitList::str() const {
    Node* temp = this->head;
    string str = "UnitList[count_vehicle=" + to_string(this->vehicleCount) + ";count_infantry=" + 
            to_string(this->infantryCount);
    
    if (!temp) return (str + "]");
    str += ";" + temp->unit->str();
    temp = temp->next;
    while (temp) {
        str += "," + temp->unit->str();
        temp = temp->next;
    }
    str += "]";
    return str;
}

int UnitList::getSizeOfUnitList() const {
    return infantryCount + vehicleCount;
}

int UnitList::getVehicleCount() const {
    return this->vehicleCount;
}

int UnitList::getInfantryCount() const {
    return this->infantryCount;
}

void UnitList::deleteSatisCombination(vector<Node*> deleteCombination, bool isInfantry) {
    Node* prev = nullptr;
    Node* cur = this->head;

    int curIndex = 0;
    if (isInfantry) {
        while (cur && cur->unit->getType() == "Infantry" && curIndex < deleteCombination.size()) {
            if (cur == deleteCombination[curIndex]) {
                Node* temp = cur;
                if (cur == head) {
                    head = head->next;
                    delete temp;
                    prev = nullptr;
                    cur = head;
                } else {
                    cur = cur->next;
                    prev->next = cur;
                    delete temp;
                }
                curIndex++;
                this->infantryCount--;
                continue;
            }
            prev = cur;
            cur = cur->next;
        }
    } else {
        while (cur && cur->unit->getType() == "Infantry") {
            prev = cur;
            cur = cur->next;
        }
        while (cur) {
            if (cur == deleteCombination[curIndex]) {
                Node* temp = cur;
                if (cur == head) {
                    head = head->next;
                    delete temp;
                    prev = nullptr;
                    cur = head;
                } else {
                    cur = cur->next;
                    prev->next = cur;
                    delete temp;
                }
                curIndex++;
                this->vehicleCount--;
                continue;
            }
            prev = cur;
            cur = cur->next;
        }
    }
    if (this->infantryCount == 0 && this->vehicleCount == 0) this->head = nullptr;
}   

Node* UnitList::getHead() const {
    return this->head;
}

void UnitList::deleteAllUnits(bool isInfantry) {
    Node* cur = this->head;

    if (isInfantry) {
        // Xóa toàn bộ Infantry từ đầu danh sách
        while (cur && cur->unit && cur->unit->getType() == "Infantry") {
            Node* temp = cur;
            cur = cur->next;
            delete temp;
        }
        this->head = cur;  // cập nhật lại head mới
        this->infantryCount = 0;
    } else {
        // Bỏ qua phần đầu là Infantry
        Node* prev = nullptr;
        while (cur && cur->unit && cur->unit->getType() == "Infantry") {
            prev = cur;
            cur = cur->next;
        }

        // Xóa từ cur đến hết
        Node* del = cur;
        while (del) {
            Node* temp = del;
            del = del->next;
            delete temp;
        }

        if (prev) {
            prev->next = nullptr;  // cập nhật liên kết
        } else {
            this->head = nullptr; // nếu toàn bộ là Vehicle
        }
        this->vehicleCount = 0;
    }
    if (this->infantryCount == 0 && this->vehicleCount == 0) this->head = nullptr;
}

void UnitList::deleteUnit(Node *unitNode) {
    if (unitNode->unit->getType() == "Infantry") this->infantryCount--;
    else this->vehicleCount--;
    if (this->head == unitNode) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }
    Node* prev = this->head;
    Node* cur = this->head->next;

    while (cur) {
        if (cur == unitNode) {
            Node* temp = cur;
            cur = cur->next; 
            prev->next= cur;
            delete temp;
            return;
        }
        prev = prev->next;
        cur = cur->next;
    }
}

Unit* UnitList::getUnitOfList(Node *unitNode) const {
    Node* cur = this->head;

    while (cur) {
        if (cur == unitNode) {
            break;
        }
        cur = cur->next;
    }
    return cur->unit;
}

//====================================== Class Army ======================================
void Army::findBestCombination(vector<Node*> &unit, int target, vector<Node*> &bestCombination) {
    int n = unit.size();
    int total = 0;
    for (int i = 0; i < n; i++) total += unit[i]->unit->getAttackScore(1);

    vector<bool> dp(total + 1, false);
    vector<int> trace(total + 1, -1); // lưu chỉ số node dùng để tạo sum s
    dp[0] = true;

    for (int i = 0; i < n; i++) {
        int val = unit[i]->unit->getAttackScore(1);
        for (int s = total; s >= val; --s) {
            if (dp[s - val] && !dp[s]) {
                dp[s] = true;
                trace[s] = i;
            }
        }
    }

    for (int s = target + 1; s <= total; ++s) {
        if (dp[s]) {
            int cur = s;
            while (cur > 0 && trace[cur] != -1) {
                int idx = trace[cur];
                bestCombination.push_back(unit[idx]);
                cur -= unit[idx]->unit->getAttackScore(1);
            }
            break;
        }
    }
}

Army::Army(Unit** unitArray, int size, string name, BattleField *battleField) {
    this->name = name;
    this->battleField = battleField;
    this->EXP = 0;
    this->LF = 0;
    // cout << size << endl << endl;
    for (int i = 0; i < size; i++) {
        if (unitArray[i]->getType() == "Vehicle") {
            LF += (unitArray[i]->getAttackScore());
        } else {
            EXP += (unitArray[i]->getAttackScore());
        }
    }

    if (this->LF > 1000) this->LF = 1000;
    else if (this->LF < 0) this->LF = 0;

    if (this->EXP > 500) this->EXP = 500;
    else if (this->EXP < 0) this->EXP = 0; 

    this->unitList = new UnitList(this->LF, this->EXP);
    for (int i = 0; i < size; i++) {
        this->unitList->insert(unitArray[i]);
    }
    // updateEXPandLF();

    /* Node* cur = this->unitList->getHead();
    while (cur) {
        cout << cur->unit->str() << endl;
        cout << cur->unit->getAttackScore(1) << endl << endl;
        cur = cur->next;
    } */
}

UnitList *Army::getUnitList() const {
    return this->unitList;
}

int Army::getEXP() const {
    return this->EXP;
}

int Army::getLF() const {
    return this->LF;
}

void Army::updateEXPandLF() {
    this->EXP = 0;
    this->LF = 0;

    Node* cur = this->unitList->getHead();
    if (!cur) return;

    while (cur->unit->getType() == "Infantry") {
        this->EXP += cur->unit->getAttackScore();
        cur = cur->next;
    }

    while (cur) {
        this->LF += cur->unit->getAttackScore();
        cur = cur->next;
    }

    if (this->LF > 1000) this->LF = 1000;
    else if (this->LF < 0) this->LF = 0;

    if (this->EXP > 500) this->EXP = 500;
    else if (this->EXP < 0) this->EXP = 0;
}

void Army::setEXP(int EXP) {
    this->EXP = EXP;
}

void Army::setLF(int LF) {
    this->LF = LF;
}

//====================================== Class LiberationArmy ======================================
LiberationArmy::LiberationArmy(Unit** unitArray, int size, string name, BattleField *battleField)
    : Army(unitArray, size, name, battleField) {}

void LiberationArmy::fight(Army *enemy, bool defense) {
    if (!defense) {
        if (this->battleField != nullptr) {
            this->battleField->getEffectOfBattleField(this);
            this->battleField->getEffectOfBattleField(enemy);
        }
        this->EXP  = ceil(this->EXP * 1.5);
        this->LF  = ceil(this->LF * 1.5);

        if (this->LF > 1000) this->LF = 1000;
        if (this->EXP > 500) this->EXP = 500;

        vector<Node*> vehicleUnits;
        vector<Node*> infantryUnits;
        vector<Node*> bestVehicleCom;
        vector<Node*> bestInfantryCom;

        Node *cur = this->unitList->getHead();
        while (cur && cur->unit->getType() == "Infantry") {
            infantryUnits.push_back(cur);
            // cout << cur->unit->str() << endl;
            // cout << cur->unit->getAttackScore(1) << endl;
            // cout << endl;
            cur = cur->next;
        }
        while (cur) {
            vehicleUnits.push_back(cur);
            // cout << cur->unit->str() << endl;
            // cout << cur->unit->getAttackScore(1) << endl;
            // cout << endl;
            cur = cur->next;
        }

        findBestCombination(infantryUnits, enemy->getEXP(), bestInfantryCom);
        findBestCombination(vehicleUnits, enemy->getLF(), bestVehicleCom);

        /* for (int i = 0; i < bestInfantryCom.size(); i++) {
            cout << bestInfantryCom[i]->unit->str() << endl;
            cout << bestInfantryCom[i]->unit->getAttackScore(1) << endl;
            cout << endl;
        }
        for (int i = 0; i < bestVehicleCom.size(); i++) {
            cout << bestVehicleCom[i]->unit->str() << endl;
            cout << bestVehicleCom[i]->unit->getAttackScore(1) << endl;
            cout << endl;
        } */
        
        
        bool infantryWin = false;
        bool vehicleWin = false;
        if (!bestInfantryCom.empty() && !bestVehicleCom.empty()) {
            bool isInfantry = true;
            this->unitList->deleteSatisCombination(bestInfantryCom, isInfantry);
            
            this->unitList->deleteSatisCombination(bestVehicleCom, !isInfantry);

            infantryWin = true;
            vehicleWin = true;
        } else if (bestInfantryCom.empty() && !bestVehicleCom.empty()) {
            if (this->EXP > enemy->getEXP()) {
                infantryWin = true;
                bool isInfantry = true;
                this->unitList->deleteAllUnits(isInfantry);
                this->unitList->deleteSatisCombination(bestVehicleCom, !isInfantry);
                vehicleWin = true;
            }
        } else if (!bestInfantryCom.empty() && bestVehicleCom.empty()) {
            if (this->LF > enemy->getLF()) {
                vehicleWin = true;
                bool isVehicle = 0;
                this->unitList->deleteAllUnits(isVehicle);
                this->unitList->deleteSatisCombination(bestInfantryCom, !isVehicle);
                infantryWin = true;
            }
        }
        
        if (infantryWin && vehicleWin) {
            Node* cur = enemy->getUnitList()->getHead();
            while (cur) {
                Node* temp = cur;
                cur = cur->next;
                if (this->unitList->insert(temp->unit)) {
                    enemy->getUnitList()->deleteUnit(temp);
                } else {
                    Unit* enemyUnit = enemy->getUnitList()->getUnitOfList(temp);
                    enemyUnit->setWeight(ceil(enemyUnit->getWeight() * 0.8));
                }
            }
        } else {
            Node* cur = this->unitList->getHead();
            while (cur) {
                cur->unit->scaleWeight(-10);
                cur = cur->next;
            }
        }

        updateEXPandLF();
        enemy->updateEXPandLF();
    } else {
    checkAgain:
        if (this->battleField != nullptr) {
            this->battleField->getEffectOfBattleField(this);
            this->battleField->getEffectOfBattleField(enemy);
        }

        this->EXP = ceil(this->EXP * 1.3);
        this->LF = ceil(this->LF * 1.3);

        if (this->LF > 1000) this->LF = 1000;
        if (this->EXP > 500) this->EXP = 500;

        if ((this->EXP < enemy->getEXP() && this->LF >= enemy->getLF())
            || (this->EXP >= enemy->getEXP() && this->LF < enemy->getLF())) {
            Node* cur = this->unitList->getHead();
            while (cur) {
                Unit* unit = cur->unit;
                unit->setQuantity(ceil(unit->getQuantity() * 0.9));
                cur = cur->next;
            }
        } else if (this->EXP < enemy->getEXP() && this->LF < enemy->getLF()) {
            Node *cur = this->unitList->getHead();
            while (cur) {
                cur->unit->increaseQuantityToNextFibonanci();
                cur = cur->next;
            }
            updateEXPandLF();
            enemy->updateEXPandLF();
            goto checkAgain;
        }

        //Update enemy unit.quantity
        Node* cur = enemy->getUnitList()->getHead();
        while (cur) {
            Unit* enemyUnit = cur->unit;
            enemyUnit->setQuantity(ceil(enemyUnit->getQuantity() * 0.8));
            if (enemyUnit->getQuantity() == 1) {
                Node* temp = cur;
                cur = cur->next;
                enemy->getUnitList()->deleteUnit(temp);
                continue;
            }
            cur = cur->next;
        }
        enemy->updateEXPandLF();
        updateEXPandLF();
    }
}      

string LiberationArmy::str() const {
    string s = "LiberationArmy[LF=" + to_string(this->LF) + ",EXP=" + to_string(this->EXP) 
    + ",unitList=" + this->unitList->str()
    + ",battleField=";
    if (battleField != nullptr) s += this->battleField->str();
    s += "]";
    return s;
}

string LiberationArmy::getName() const {
    return "LiberationArmy";
}

//====================================== Class ARVN ======================================
ARVN::ARVN(Unit** unitArray, int size, string name, BattleField *battleField)
        : Army(unitArray, size, name, battleField) {}

void ARVN::fight(Army *enemy, bool defense) {
    if (!defense) {
    checkAgain:
        if (this->battleField != nullptr) {
            this->battleField->getEffectOfBattleField(this);
            this->battleField->getEffectOfBattleField(enemy);
        }

        enemy->setEXP(ceil(enemy->getEXP() * 1.3));
        enemy->setLF(ceil(enemy->getLF() * 1.3));

        if (enemy->getEXP() > 500) enemy->setEXP(500);
        if (enemy->getLF() > 1000) enemy->setLF(1000);


        if ((this->EXP > enemy->getEXP() && this->LF <= enemy->getLF())
            || (this->EXP <= enemy->getEXP() && this->LF > enemy->getLF())) {
            Node* cur = enemy->getUnitList()->getHead();
            while (cur) {
                Unit* enemyUnit = cur->unit;
                enemyUnit->setQuantity(ceil(enemyUnit->getQuantity() * 0.9));
                cur = cur->next;
            }
        } else if (this->EXP > enemy->getEXP() && this->LF > enemy->getLF()) {
            Node *cur = enemy->getUnitList()->getHead();
            while (cur) {
                cur->unit->increaseQuantityToNextFibonanci();
                cur = cur->next;
            }
            enemy->updateEXPandLF();
            updateEXPandLF();
            goto checkAgain;
        }

        Node* cur = this->unitList->getHead();
        while (cur) {
            Unit* unit = cur->unit;
            unit->setQuantity(ceil(unit->getQuantity() * 0.8));
            if (unit->getQuantity() == 1) {
                Node* temp = cur;
                cur = cur->next;
                this->unitList->deleteUnit(temp);
                continue;
            }
            cur = cur->next;
        }
        updateEXPandLF();
        enemy->updateEXPandLF();
    } else  {
        if (this->battleField != nullptr) {
            this->battleField->getEffectOfBattleField(this);
            this->battleField->getEffectOfBattleField(enemy);
        }

        enemy->setEXP(ceil(enemy->getEXP() * 1.5));
        enemy->setLF(ceil(enemy->getLF() * 1.5));

        if (enemy->getEXP() > 500) enemy->setEXP(500);
        if (enemy->getLF() > 1000) enemy->setLF(1000);
        
        vector<Node*> vehicleUnits;
        vector<Node*> infantryUnits;
        vector<Node*> bestVehicleCom;
        vector<Node*> bestInfantryCom;

        Node *cur = enemy->getUnitList()->getHead();
        while (cur && cur->unit->getType() == "Infantry") {
            infantryUnits.push_back(cur);
            cur = cur->next;
        }
        while (cur) {
            vehicleUnits.push_back(cur);
            cur = cur->next;
        }

        findBestCombination(infantryUnits, this->EXP, bestInfantryCom);
        findBestCombination(vehicleUnits, this->LF, bestVehicleCom);


        bool enemy_infantryWin = false;
        bool enemy_vehicleWin = false;
        if (!bestInfantryCom.empty() && !bestVehicleCom.empty()) {
            bool isInfantry = true;
            enemy->getUnitList()->deleteSatisCombination(bestInfantryCom, isInfantry);
            enemy->getUnitList()->deleteSatisCombination(bestVehicleCom, !isInfantry);
            enemy_infantryWin = true;
            enemy_vehicleWin = true;
        } else if (bestInfantryCom.empty() && !bestVehicleCom.empty()) {
            if (this->EXP < enemy->getEXP()) {
                enemy_infantryWin = true;
                enemy_vehicleWin = true;
                bool isInfantry = true;
                enemy->getUnitList()->deleteAllUnits(isInfantry);
                enemy->getUnitList()->deleteSatisCombination(bestVehicleCom, !isInfantry);
            }
        } else if (!bestInfantryCom.empty() && bestVehicleCom.empty()) {
            if (this->LF < enemy->getLF()) {
                enemy_vehicleWin = true;
                enemy_infantryWin = true;
                bool isVehicle = 0;
                enemy->getUnitList()->deleteAllUnits(isVehicle);
                enemy->getUnitList()->deleteSatisCombination(bestInfantryCom, !isVehicle);
            }
        }
        
        if (enemy_infantryWin && enemy_vehicleWin) {
            Node* cur = this->unitList->getHead();
            while (cur) {
                Node* temp = cur;
                cur = cur->next;
                if (enemy->getUnitList()->insert(temp->unit)) {
                    this->unitList->deleteUnit(temp);
                } else {
                    Unit* unit = this->unitList->getUnitOfList(temp);
                    unit->setWeight(ceil(unit->getWeight() * 0.8));
                }
            }
        } else {
            Node* cur = enemy->getUnitList()->getHead();
            while (cur) {
                cur->unit->scaleWeight(-10);
                cur = cur->next;
            }           
        }

        updateEXPandLF();
        enemy->updateEXPandLF();
    }
}

string ARVN::str() const {
    string s = "ARVN[LF=" + to_string(this->LF) + ",EXP=" + to_string(this->EXP) 
    + ",unitList=" + this->unitList->str()
    + ",battleField=";
    if (battleField != nullptr) s += this->battleField->str();
    s += "]";
    return s;
}

string ARVN::getName() const {
    return "ARVN";
}

//====================================== Class TerrainElement ======================================
TerrainElement::TerrainElement(Position pos) : pos(pos) {};

double TerrainElement::getDistance(const Position& pos1, const Position& pos2) {
    return sqrt((pos1.getRow() - pos2.getRow()) * (pos1.getRow() - pos2.getRow()) +
                (pos1.getCol() - pos2.getCol()) * (pos1.getCol() - pos2.getCol()));
}

//====================================== Class Road ======================================
Road::Road(Position pos) : TerrainElement(pos) {};

//====================================== Class Mountain ======================================
Mountain::Mountain(Position pos) : TerrainElement(pos) {};

void Mountain::getEffect(Army *army) {
    Node* cur = army->getUnitList()->getHead();
    if (cur == nullptr) return;

    if (army->getName() == "LiberationArmy") {
        while (cur && cur->unit->getType() == "Infantry") {
            if (getDistance(cur->unit->getCurrentPosition(), this->pos) <= 2.0) {
                army->setEXP(ceil(army->getEXP() + 0.3 * cur->unit->getAttackScore(1)));
                if (army->getEXP() > 500) army->setEXP(500);
                cur = cur->next;
                continue;
            }
            cur = cur->next;
        }

        while (cur) {
            if (getDistance(cur->unit->getCurrentPosition(), this->pos) <= 2.0) {
                army->setLF(ceil(army->getLF() - 0.1 * cur->unit->getAttackScore(1)));
                if (army->getLF() < 0) army->setLF(0);
                cur = cur->next;
                continue;
            }
            cur = cur->next;
        }
    } else {
        while (cur && cur->unit->getType() == "Infantry") {
            if (getDistance(cur->unit->getCurrentPosition(), this->pos) <= 4.0) {
                army->setEXP(ceil(army->getEXP() + 0.2 * cur->unit->getAttackScore(1)));
                if (army->getEXP() > 500) army->setEXP(500);
                cur = cur->next;
                continue;
            }
            cur = cur->next;
        }

        while (cur) {
            if (getDistance(cur->unit->getCurrentPosition(), this->pos) <= 4.0) {
                army->setLF(ceil(army->getLF() - 0.05 * cur->unit->getAttackScore(1)));
                if (army->getLF() < 0) army->setLF(0);
                cur = cur->next;
                continue;
            }
            cur = cur->next;
        }
    }

}

//====================================== Class River ======================================
River::River(Position pos) : TerrainElement(pos) {};

void River::getEffect(Army *army) {
    Node* cur = army->getUnitList()->getHead();
    if (cur == nullptr) return;

    while (cur && cur->unit->getType() == "Infantry") {
        if (getDistance(cur->unit->getCurrentPosition(), this->pos) <= 2.0) {
            cur->unit->setAttackScore(ceil(cur->unit->getAttackScore(1) * 0.9));
            cur = cur->next;
            continue;
        }
        cur = cur->next;
    } 
}

//====================================== Class Urban ======================================
Urban::Urban(Position pos) : TerrainElement(pos) {};

void Urban::getEffect(Army *army) {
    Node* cur = army->getUnitList()->getHead();
    if (cur == nullptr) return;
    double distance = 0;

    if (army->getName() == "LiberationArmy") {
        while (cur && cur->unit->getType() == "Infantry" ) {
            distance = getDistance(cur->unit->getCurrentPosition(), this->pos);
            if ((((Infantry*)(cur->unit))->getInfantryType() == SPECIALFORCES 
                || ((Infantry*)(cur->unit))->getInfantryType() == REGULARINFANTRY) 
                && distance <= 5.0) {
                // cout << cur->unit->getAttackScore(1) << endl;
                int attackScoreIncrease = ceil(cur->unit->getAttackScore(1) * 2.0 / distance);
                // cout << distance << endl;
                // cout << attackScoreIncrease << endl;
                cur->unit->setAttackScore(cur->unit->getAttackScore(1) + attackScoreIncrease);
                // cout << cur->unit->getAttackScore(1) << endl;
                cur = cur->next;
                continue;
            }
            cur = cur->next;
        }

        while (cur) {
            distance = getDistance(cur->unit->getCurrentPosition(), this->pos);
            if (distance <= 2.0 && ((Vehicle*)(cur->unit))->getVehicleType() == ARTILLERY) {
                cur->unit->setAttackScore(cur->unit->getAttackScore(1) * 0.5);
                cur = cur->next;
                continue;
            }
            cur = cur->next;
        }
    } else {
        while (cur && cur->unit->getType() == "Infantry") {
            distance = getDistance(cur->unit->getCurrentPosition(), this->pos);
            if (distance <= 3.0 && ((Infantry*)(cur->unit))->getInfantryType() == REGULARINFANTRY) {
                int attackScoreIncrease = ceil(cur->unit->getAttackScore(1) * 3.0 / (distance * 2.0));
                cur->unit->setAttackScore(cur->unit->getAttackScore(1) + attackScoreIncrease);
                cur = cur->next;
                continue;
            }
            cur = cur->next;
        }
    }
}

//====================================== Class Fortification ======================================
Fortification::Fortification(Position pos) : TerrainElement(pos) {};

void Fortification::getEffect(Army *army) {
    Node* cur = army->getUnitList()->getHead();
    if (cur == nullptr) return;
    double distance = getDistance(cur->unit->getCurrentPosition(), this->pos);

    if (army->getName() == "LiberationArmy") {
        while (cur) {
            distance = getDistance(cur->unit->getCurrentPosition(), this->pos);
            if (distance <= 2.0) {
                cur->unit->setAttackScore(ceil(cur->unit->getAttackScore(1) * 0.8));
                cur = cur->next;
                continue;
            }
            cur = cur->next;
        }
    } else {
        while (cur) {
            distance = getDistance(cur->unit->getCurrentPosition(), this->pos);
            if (distance <= 2.0) {
                cur->unit->setAttackScore(ceil(cur->unit->getAttackScore(1) * 1.2));
                cur = cur->next;
                continue;
            }
            cur = cur->next;
        }
    }
}

//====================================== Class SpecialZone ======================================
SpecialZone::SpecialZone(Position pos) : TerrainElement(pos) {};

void SpecialZone::getEffect(Army *army) {
    Node* cur = army->getUnitList()->getHead();
    if (cur == nullptr) return;
    double distance = getDistance(cur->unit->getCurrentPosition(), this->pos);

    while (cur) {
        distance = getDistance(cur->unit->getCurrentPosition(), this->pos);
        if (distance <= 1.0) {
            cur->unit->setAttackScore(0);
            cur = cur->next;
            continue;
        }
        cur = cur->next;
    }
}

//====================================== Class BattleField ======================================
BattleField::BattleField(int n_rows, int n_cols, vector<Position *> arrayForest,
                        vector<Position *> arrayRiver, vector<Position *> arrayFortification,
                        vector<Position *> arrayUrban, vector<Position *> arraySpecialZone) {
    this->n_cols = n_cols;
    this->n_rows = n_rows;
    terrain = new TerrainElement**[n_rows];
    for (int i = 0; i < n_rows; i++) {
        terrain[i] = new TerrainElement*[n_cols];
        for (int j = 0; j < n_cols; j++) {
            terrain[i][j] = nullptr; // Initialize with nullptr
        }
    }

    for (int i = 0; i < arrayForest.size(); i++) {
        terrain[arrayForest[i]->getRow()][arrayForest[i]->getCol()] = new Mountain(*arrayForest[i]);
    }

    for (int i = 0; i < arrayRiver.size(); i++) {
        terrain[arrayRiver[i]->getRow()][arrayRiver[i]->getCol()] = new River(*arrayRiver[i]);
    }

    for (int i = 0; i < arrayFortification.size(); i++) {
        terrain[arrayFortification[i]->getRow()][arrayFortification[i]->getCol()] = new Fortification(*arrayFortification[i]);
    }

    for (int i = 0; i < arrayUrban.size(); i++) {
        terrain[arrayUrban[i]->getRow()][arrayUrban[i]->getCol()] = new Urban(*arrayUrban[i]);
    }

    for (int i = 0; i < arraySpecialZone.size(); i++) {
        terrain[arraySpecialZone[i]->getRow()][arraySpecialZone[i]->getCol()] = new SpecialZone(*arraySpecialZone[i]);
    }

    for (int i = 0; i < n_rows; i++) {
        for (int j = 0; j < n_cols; j++) {
            if (terrain[i][j] == nullptr) terrain[i][j] = new Road(Position(i, j));
        }
    }
}

BattleField::~BattleField() {
    for (int i = 0; i < n_rows; i++) {
        for (int j = 0; j < n_cols; j++) {
            delete terrain[i][j];
        }
        delete[] terrain[i];
    }
    delete[] terrain;
}

string BattleField::str() const {
    return "BattleField[n_rows=" + to_string(n_rows) + ",n_cols=" +to_string(n_cols) + "]"; 
}

void BattleField::getEffectOfBattleField(Army* army) {
    for (int i = 0; i < this->n_rows; i++) {
        for (int j = 0; j < this->n_cols; j++) {
            this->terrain[i][j]->getEffect(army);
        }
    }

    if (army->getLF() > 1000) army->setLF(1000);
    else if (army->getLF() < 0) army->setLF(0);

    if (army->getEXP() > 500) army->setEXP(500);
    else if (army->getEXP() < 0) army->setEXP(0); 
}

TerrainElement* BattleField::getElement(int r, int c) const {
    if (r >= n_rows || c >= n_cols) return nullptr;
    return terrain[r][c];
}

//====================================== Class HCMCampain ======================================
HCMCampaign::HCMCampaign(const string& config_file_path) {
    this->config = new Configuration(config_file_path);

    this->battleField = new BattleField(this->config->getNumRows(), this->config->getNumCols(), 
                                        this->config->getArrayForest(), this->config->getArrayRiver(), 
                                        this->config->getArrayFortification(), this->config->getArrayUrban(),
                                        this->config->getArraySpecialZone());
    
    this->liberationArmy = new LiberationArmy(this->config->getLibUnitList(), this->config->getSizeOfLibUnits(), "LiberationArmy", this->battleField);

    this->arvn = new ::ARVN(this->config->getArUnitList(), this->config->getSizeOfArUnits(), "ARVN", this->battleField);

}

void HCMCampaign::run() {
    
    bool defense = true;
    if (this->config->getEventCode() < 75) {
        this->liberationArmy->fight(arvn, !defense);
        // this->arvn->fight(liberationArmy, defense);
    }
    else {
        this->liberationArmy->fight(arvn, defense);
        // this->arvn->fight(liberationArmy, !defense);

        
        // Phan cong
        this->liberationArmy->fight(arvn, !defense);
        // this->arvn->fight(liberationArmy, defense);
    }

    Node* libCur = liberationArmy->getUnitList()->getHead();
    while (libCur) {
        if (libCur->unit->getAttackScore() <= 5) {
            Node* temp = libCur;
            libCur = libCur->next;
            liberationArmy->getUnitList()->deleteUnit(temp);
            continue;
        }
        libCur = libCur->next;
    }

    Node* arCur = arvn->getUnitList()->getHead();
    while (arCur) {
        if (arCur->unit->getAttackScore() <= 5) {
            Node* temp = arCur;
            arCur = arCur->next;
            arvn->getUnitList()->deleteUnit(temp);
            continue;
        }
        arCur = arCur->next;
    }
    liberationArmy->updateEXPandLF();
    arvn->updateEXPandLF();
}

string HCMCampaign::printResult() const {
    /* cout << this->liberationArmy->str() << endl << endl;
    cout << this->arvn->str() << endl << endl; */
    return "LIBERATIONARMY[LF=" + to_string(this->liberationArmy->getLF())
             + ",EXP=" +to_string(this->liberationArmy->getEXP()) + "]-ARVN[LF=" 
             + to_string(this->arvn->getLF()) + ",EXP=" + to_string(this->arvn->getEXP()) + "]";
}

////////////////////////////////////////////////
/// END OF STUDENT'S ANSWER
////////////////////////////////////////////////