#include <iostream>
#include <queue>
#include <string>

using namespace std;

void clearScreen() {
    cout << "\033[2J\033[H";
    cout.flush();
}

/* ============================================================
   LINKED LIST 
   ============================================================ */

struct nutritionPlan {
    int clientID;
    string planName;
    int calories;
    string goal;
    nutritionPlan* next;
};

nutritionPlan* planHead = nullptr;

/* ============================================================
   STACK  
   ============================================================ */

struct adjustment {
    int clientID;
    string fieldName;
    string oldValue;
    string newValue;
};

const int MAX_SIZE = 100;
adjustment adjustStack[MAX_SIZE];
int topX = -1;

/* ============================================================
   BST 
   ============================================================ */

struct clientnode {
    int clientid;
    string clientName;
    clientnode* left;
    clientnode* right;
};

clientnode* clientroot = nullptr;

/* ============================================================
                    LINKED LIST FUNCTIONS  
   ============================================================ */

bool isclientExist(int id) {
    nutritionPlan* current = planHead;
    while (current != nullptr) {
        if (current->clientID == id) {
            cout << "the client is already exist\n";
            return true;
        }
        current = current->next;
    }
    return false;
}

void insertatBEG(int clientID, string planName, int calories, string goal) {
    if (isclientExist(clientID))
        return;

    nutritionPlan* newNode = new nutritionPlan;
    newNode->clientID = clientID;
    newNode->planName = planName;
    newNode->calories = calories;
    newNode->goal = goal;
    newNode->next = planHead;
    planHead = newNode;
}

void insertatend(int clientID, string planName, int calories, string goal) {
    if (isclientExist(clientID))
        return;

    nutritionPlan* newNode = new nutritionPlan;
    newNode->clientID = clientID;
    newNode->planName = planName;
    newNode->calories = calories;
    newNode->goal = goal;
    newNode->next = nullptr;

    if (planHead == nullptr) {
        planHead = newNode;
        return;
    }

    nutritionPlan* current = planHead;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
}

void insertatposition(int clientID, string planName, int position, int calories, string goal) {
    if (isclientExist(clientID))
        return;
    if (position < 1)
        return;
    if (position == 1) {
        insertatBEG(clientID, planName, calories, goal);
        return;
    }

    nutritionPlan* newNode = new nutritionPlan;
    newNode->clientID = clientID;
    newNode->planName = planName;
    newNode->calories = calories;
    newNode->goal = goal;

    nutritionPlan* current = planHead;
    for (int i = 1; i < position - 1; i++) {
        if (current == nullptr) {
            delete newNode;
            return;
        }
        current = current->next;
    }
    if (current == nullptr) {
        delete newNode;
        return;
    }

    newNode->next = current->next;
    current->next = newNode;
}

void choosePlan(int choice, string& planName, string& goal, int& calories) {
    if (choice == 1) {
        planName = "Weight Loss Plan";
        goal = "Lose Weight";
        calories = 1500;
    }
    else if (choice == 2) {
        planName = "Weight Maintenance Plan";
        goal = "Maintain Weight";
        calories = 2000;
    }
    else if (choice == 3) {
        planName = "Weight Gain Plan";
        goal = "Gain Weight";
        calories = 2500;
    }
}

void deleteatbeg() {
    if (planHead == nullptr)
        return;

    nutritionPlan* temp = planHead;
    planHead = planHead->next;
    delete temp;
}

void deletenode(int position) {
    if (planHead == nullptr || position < 1)
        return;

    if (position == 1) {
        deleteatbeg();
        return;
    }

    nutritionPlan* current = planHead;
    for (int i = 1; i < position - 1; i++) {
        if (current == nullptr)
            return;
        current = current->next;
    }

    if (current == nullptr || current->next == nullptr)
        return;

    nutritionPlan* temp = current->next;
    current->next = temp->next;
    delete temp;
}

void deleteatend() {
    if (planHead == nullptr)
        return;

    if (planHead->next == nullptr) {
        delete planHead;
        planHead = nullptr;
        return;
    }

    nutritionPlan* current = planHead;
    while (current->next->next != nullptr)
        current = current->next;

    delete current->next;
    current->next = nullptr;
}

bool search(int id) {
    nutritionPlan* current = planHead;
    while (current != nullptr) {
        if (current->clientID == id)
            return true;
        current = current->next;
    }
    return false;
}

void display() {
    if (planHead == nullptr) {
        cout << "List is Empty!\n";
        return;
    }

    nutritionPlan* current = planHead;
    while (current != nullptr) {
        cout << "\n--------------------\n";
        cout << "Client ID: " << current->clientID << "\n";
        cout << "Plan Name: " << current->planName << "\n";
        cout << "Calories: " << current->calories << "\n";
        cout << "Goal: " << current->goal << "\n";
        current = current->next;
    }
    cout << "\n";
}

/* ============================================================
                   STACK FUNCTIONS  
   ============================================================ */

bool STisempty() {
    return topX == -1;
}

bool STisFull() {
    return topX == MAX_SIZE - 1;
}

int stackSize() {
    return topX + 1;
}

void STpush(adjustment value) {
    if (STisFull()) {
        cout << "Stack OVERFLOW! Cannot add adjustment\n";
        return;
    }
    topX++;
    adjustStack[topX] = value;
    cout << "Adjustment has been added successfully\n";
}

bool STpop(adjustment& removed) {
    if (STisempty()) {
        cout << "STACK UNDERFLOW! Stack is empty\n";
        return false;
    }
    removed = adjustStack[topX];
    topX--;
    return true;
}

bool Topstack(adjustment& value) {
    if (STisempty()) {
        cout << "Stack is empty, no adjustment is available\n";
        return false;
    }
    value = adjustStack[topX];
    return true;
}

void STdisplaytop() {
    adjustment latest;
    if (Topstack(latest)) {
        cout << "**** LATEST ADJUSTMENT ****\n";
        cout << "CLIENT ID: " << latest.clientID << "\n";
        cout << "FIELD CHANGED: " << latest.fieldName << "\n";
        cout << "OLD VALUE: " << latest.oldValue << "\n";
        cout << "NEW VALUE: " << latest.newValue << "\n";
    }
}

void STUndoLatestAdjustment() {
    if (STisempty()) {
        cout << "NO AVAILABLE ADJUSTMENTS TO UNDO\n";
        return;
    }

    adjustment removed;
    if (!Topstack(removed))
        return;

    nutritionPlan* current = planHead;
    while (current != nullptr) {
        if (current->clientID == removed.clientID)
            break;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Client not found. Cannot undo adjustment\n";
        return;
    }

    if (removed.fieldName == "PLAN NAME") {
        current->planName = removed.oldValue;
    }
    else if (removed.fieldName == "DAILY CALORIES") {
        current->calories = stoi(removed.oldValue);
    }
    else if (removed.fieldName == "GOAL") {
        current->goal = removed.oldValue;
    }
    else {
        cout << "Unknown adjustment field\n";
        return;
    }

    if (STpop(removed)) {
        cout << "LATEST ADJUSTMENT HAS BEEN UNDONE\n";
        cout << "**** RESTORED ADJUSTMENT ****\n";
        cout << "CLIENT ID: " << removed.clientID << "\n";
        cout << "FIELD CHANGED: " << removed.fieldName << "\n";
        cout << "OLD VALUE: " << removed.oldValue << "\n";
        cout << "NEW VALUE: " << removed.newValue << "\n";
    }
}

void STupdateplans() {
    int id, choice, newCALORIES;
    string newVALUETYPE;

    cout << "Enter Client ID: ";
    cin >> id;
    cin.ignore(1000, '\n');

    nutritionPlan* current = planHead;
    while (current != nullptr) {
        if (current->clientID == id)
            break;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Client Not Found!\n";
        return;
    }

    cout << "1- Update Plan Name\n";
    cout << "2- Update Daily Calories\n";
    cout << "3- Update Goal\n";
    cout << "Enter Your Choice: ";
    cin >> choice;
    cin.ignore(1000, '\n');

    adjustment NEWUPDATE;
    NEWUPDATE.clientID = current->clientID;

    if (choice == 1) {
        NEWUPDATE.fieldName = "PLAN NAME";
        cout << "Enter New Plan Name: ";
        getline(cin, newVALUETYPE);
        NEWUPDATE.oldValue = current->planName;
        NEWUPDATE.newValue = newVALUETYPE;
    }
    else if (choice == 2) {
        NEWUPDATE.fieldName = "DAILY CALORIES";
        cout << "Enter New Calories: ";
        cin >> newCALORIES;
        cin.ignore(1000, '\n');
        if (newCALORIES <= 0) {
            cout << "Invalid Calories!\n";
            return;
        }
        NEWUPDATE.oldValue = to_string(current->calories);
        NEWUPDATE.newValue = to_string(newCALORIES);
    }
    else if (choice == 3) {
        NEWUPDATE.fieldName = "GOAL";
        cout << "Enter New Goal: ";
        getline(cin, newVALUETYPE);
        NEWUPDATE.oldValue = current->goal;
        NEWUPDATE.newValue = newVALUETYPE;
    }
    else {
        cout << "Invalid Choice\n";
        return;
    }

    if (STisFull()) {
        cout << "Stack overflow! Cannot add adjustment\n";
        return;
    }

    STpush(NEWUPDATE);

    if (choice == 1)
        current->planName = newVALUETYPE;
    else if (choice == 2)
        current->calories = newCALORIES;
    else if (choice == 3)
        current->goal = newVALUETYPE;

    cout << "NUTRITION PLAN HAS BEEN UPDATED SUCCESSFULLY\n";
}

void STDisplayconsulationUPDATES() {
    if (STisempty()) {
        cout << "NO AVAILABLE ADJUSTMENTS\n";
        return;
    }

    cout << "RECENT CONSULTATION UPDATES (ADJUSTMENTS)\n";
    for (int i = topX; i >= 0; i--) {
        cout << "CLIENT ID: " << adjustStack[i].clientID << "\n";
        cout << "FIELD CHANGED: " << adjustStack[i].fieldName << "\n";
        cout << "OLD VALUE: " << adjustStack[i].oldValue << "\n";
        cout << "NEW VALUE: " << adjustStack[i].newValue << "\n";
        cout << "%% END OF UPDATE %%\n";
    }
}

/* ============================================================
                 BST FUNCTIONS  
   ============================================================ */

clientnode* createnode(int id, const string& name) {
    clientnode* newnode = new clientnode;
    newnode->clientid = id;
    newnode->clientName = name;
    newnode->left = nullptr;
    newnode->right = nullptr;
    return newnode;
}

bool searchclient(clientnode* root, int id) {
    while (root != nullptr) {
        if (root->clientid == id)
            return true;
        if (id > root->clientid)
            root = root->right;
        else
            root = root->left;
    }
    return false;
}

clientnode* findclient(clientnode* root, int id) {
    while (root != nullptr) {
        if (root->clientid == id)
            return root;
        if (id > root->clientid)
            root = root->right;
        else
            root = root->left;
    }
    return nullptr;
}

clientnode* insertclient(clientnode* root, int id, const string& name) {
    if (root == nullptr)
        return createnode(id, name);

    clientnode* current = root;
    clientnode* parent = nullptr;

    while (current != nullptr) {
        parent = current;
        if (id == current->clientid)
            return root;
        if (id < current->clientid)
            current = current->left;
        else
            current = current->right;
    }

    clientnode* newnode = createnode(id, name);
    if (id < parent->clientid)
        parent->left = newnode;
    else
        parent->right = newnode;

    return root;
}

clientnode* findminimum(clientnode* root) {
    if (root == nullptr)
        return nullptr;
    while (root->left != nullptr)
        root = root->left;
    return root;
}

clientnode* deleteclient(clientnode* root, int id) {
    if (root == nullptr)
        return root;

    if (id < root->clientid) {
        root->left = deleteclient(root->left, id);
    }
    else if (id > root->clientid) {
        root->right = deleteclient(root->right, id);
    }
    else {
        if (root->left == nullptr) {
            clientnode* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == nullptr) {
            clientnode* temp = root->left;
            delete root;
            return temp;
        }

        clientnode* temp = findminimum(root->right);
        root->clientid = temp->clientid;
        root->clientName = temp->clientName;
        root->right = deleteclient(root->right, temp->clientid);
    }

    return root;
}

void inorder(clientnode* root) {
    if (root != nullptr) {
        inorder(root->left);
        cout << "ID: " << root->clientid
            << " | Name: " << root->clientName << "\n";
        inorder(root->right);
    }
}

void preorder(clientnode* root) {
    if (root != nullptr) {
        cout << "ID: " << root->clientid
            << " | Name: " << root->clientName << "\n";
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(clientnode* root) {
    if (root != nullptr) {
        postorder(root->left);
        postorder(root->right);
        cout << "ID: " << root->clientid
            << " | Name: " << root->clientName << "\n";
    }
}

void destroyTree(clientnode* root) {
    if (root != nullptr) {
        destroyTree(root->left);
        destroyTree(root->right);
        delete root;
    }
}

void addclient(int id, const string& name) {
    if (searchclient(clientroot, id)) {
        cout << "Client ID already exists.\n";
        return;
    }
    clientroot = insertclient(clientroot, id, name);
    cout << "Client added successfully.\n";
}

void lookupclient(int id) {
    clientnode* found = findclient(clientroot, id);
    if (found != nullptr) {
        cout << "Client found.\n";
        cout << "ID: " << found->clientid << "\n";
        cout << "Name: " << found->clientName << "\n";
    }
    else {
        cout << "Client not found.\n";
    }
}

void removeclient(int id) {
    if (searchclient(clientroot, id)) {
        clientroot = deleteclient(clientroot, id);
        cout << "Client deleted successfully.\n";
    }
    else {
        cout << "Client ID does not exist.\n";
    }
}

void displayclients() {
    if (clientroot == nullptr) {
        cout << "No clients found.\n";
    }
    else {
        cout << "Clients:\n";
        inorder(clientroot);
    }
}

int countClients(clientnode* root) {
    if (root == nullptr)
        return 0;
    return 1 + countClients(root->left) + countClients(root->right);
}

/* ============================================================
                     QUEUE 
   ============================================================ */


struct QFollowUpRequest
{
    string clientName;
    int clientId;
    string date;
    string note;
};

struct QNode
{
    QFollowUpRequest data;
    QNode* next;
    QNode(const QFollowUpRequest& f) : data(f), next(nullptr) {}
};

class Queue
{
private:
    QNode* front;
    QNode* rear;
    int count;

    static void printRecord(const QFollowUpRequest& f)
    {
        cout << "Name: " << f.clientName << endl
            << "Client ID: " << f.clientId << endl
            << "Date: " << f.date << endl
            << "Note: " << f.note << endl;
    }

public:
    Queue() : front(nullptr), rear(nullptr), count(0) {}
    ~Queue()
    {
        while (!QisEmpty()) Qdequeue();
    }

    bool QisEmpty() const
    {
        return count == 0;
    }

    int Qsize() const
    {
        return count;
    }

    void Qenqueue(const QFollowUpRequest& f)
    {
        QNode* n = new QNode(f);
        if (QisEmpty())
            front = rear = n;
        else
        {
            rear->next = n;
            rear = n;
        }
        count++;
        cout << "Follow-up Request added for " << f.clientName << endl;
    }

    void Qdequeue()
    {
        if (QisEmpty())
        {
            cout << "Queue is empty. Nothing to remove. " << endl;
            return;
        }
        QNode* temp = front;
        cout << "Follow-up Request completed for " << temp->data.clientName << endl;
        front = front->next;
        if (front == NULL)
        {
            rear = NULL;
        }
        delete temp;
        count--;
    }
    void Qfront() const
    {
        if (QisEmpty())
        {
            cout << "Queue is empty " << endl;
            return;
        }
        cout << "Next follow-up request is for " << front->data.clientName << endl;
        cout << "Client ID: " << front->data.clientId << endl
            << "Date: " << front->data.date << endl
            << "Note: " << front->data.note << endl;
        cout << endl;
    }
    void display() const
    {
        if (QisEmpty())
        {
            cout << "No follow-up request scheduled" << endl;
            return;
        }
        cout << "Follow-Up request: " << count << "\n";
        QNode* current = front;
        while (current != nullptr) {
            printRecord(current->data);
            cout << "\n";
            current = current->next;
        }
        cout << "-----------------------------" << endl;
    }
};

Queue followUpQueue;

//-----------Input from user-----------//

QFollowUpRequest readFollowUp() {
    QFollowUpRequest f;
    cout << "Enter Client ID: ";
    while (!(cin >> f.clientId)) {
        cin.clear();
        cin.ignore();
        cout << "Please check your Client ID and try again: ";
    }
    cin.ignore();
    cout << "Follow-up date (YYYY-MM-DD): ";
    getline(cin, f.date);
    cout << "Note: ";
    getline(cin, f.note);
    return f;
}

/* ============================================================
                 MAIN 
   ============================================================ */

int main() {
    while (true) {
        clearScreen();

        cout << "\n==========================================\n";
        cout << " NUTRITION CONSULTATION FOLLOW-UP MANAGER\n";
        cout << "==========================================\n";
        cout << "Clients: " << countClients(clientroot)
            << " | Follow Ups: " << followUpQueue.Qsize()
            << " | Updates: " << stackSize() << "\n";
        cout << "------------------------------------------\n";
        cout << " 1. Add Client + Plan at Beginning\n";
        cout << " 2. Add Client + Plan at End\n";
        cout << " 3. Add Client + Plan at Position\n";
        cout << " 4. Delete Client + Plan at Beginning\n";
        cout << " 5. Delete Client + Plan at End\n";
        cout << " 6. Delete Client + Plan at Position\n";
        cout << " 7. Search Client by ID\n";
        cout << " 8. Display All Clients + Plans\n";
        cout << " 9. Update Plan\n";
        cout << "10. Display Latest Adjustment\n";
        cout << "11. Display All Adjustments\n";
        cout << "12. Undo Latest Adjustment\n";
        cout << "13. Updates Count\n";
        cout << "14. Check Updates Empty\n";
        cout << "15. Add Follow Up\n";
        cout << "16. Process Next Follow Up\n";
        cout << "17. View Next Follow Up\n";
        cout << "18. Follow Ups Count\n";
        cout << "19. Check Follow Ups Empty\n";
        cout << "20. Display Follow Ups\n";
        cout << " 0. Exit\n";
        cout << "------------------------------------------\n";

        int choice;
        cout << "Enter your choice: ";
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Enter a number: ";
        }
        cin.ignore(1000, '\n');

        if (choice == 0) {
            cout << "Exiting program...\n";
            break;
        }

        switch (choice) {
        case 1: {
            int clientID, planChoice;
            string clientName, planName, goal;
            int calories = 0;

            cout << "Enter Client ID: ";
            cin >> clientID;
            cin.ignore(1000, '\n');

            if (searchclient(clientroot, clientID)) {
                cout << "Client ID already exists.\n";
                break;
            }

            if (isclientExist(clientID)) {
                break;
            }

            cout << "Enter Client Name: ";
            getline(cin, clientName);

            if (clientName.empty()) {
                cout << "Client name cannot be empty.\n";
                break;
            }

            cout << "\nChoose a Nutrition Plan:\n";
            cout << "1. Weight Loss Plan (1500 Calories)\n";
            cout << "2. Weight Maintenance Plan (2000 Calories)\n";
            cout << "3. Weight Gain Plan (2500 Calories)\n";
            cout << "Enter your choice: ";
            cin >> planChoice;
            cin.ignore(1000, '\n');

            if (planChoice < 1 || planChoice > 3) {
                cout << "Invalid Plan Choice!\n";
                break;
            }

            choosePlan(planChoice, planName, goal, calories);
            insertatBEG(clientID, planName, calories, goal);

            clientroot = insertclient(clientroot, clientID, clientName);
            cout << "Client and plan added successfully at the beginning.\n";
            break;
        }

        case 2: {
            int clientID, planChoice;
            string clientName, planName, goal;
            int calories = 0;

            cout << "Enter Client ID: ";
            cin >> clientID;
            cin.ignore(1000, '\n');

            if (searchclient(clientroot, clientID)) {
                cout << "Client ID already exists.\n";
                break;
            }

            if (isclientExist(clientID)) {
                break;
            }

            cout << "Enter Client Name: ";
            getline(cin, clientName);

            if (clientName.empty()) {
                cout << "Client name cannot be empty.\n";
                break;
            }

            cout << "\nChoose a Nutrition Plan:\n";
            cout << "1. Weight Loss Plan (1500 Calories)\n";
            cout << "2. Weight Maintenance Plan (2000 Calories)\n";
            cout << "3. Weight Gain Plan (2500 Calories)\n";
            cout << "Enter your choice: ";
            cin >> planChoice;
            cin.ignore(1000, '\n');

            if (planChoice < 1 || planChoice > 3) {
                cout << "Invalid Plan Choice!\n";
                break;
            }

            choosePlan(planChoice, planName, goal, calories);
            insertatend(clientID, planName, calories, goal);

            clientroot = insertclient(clientroot, clientID, clientName);
            cout << "Client and plan added successfully at the end.\n";
            break;
        }

        case 3: {
            int clientID, planChoice, position;
            string clientName, planName, goal;
            int calories = 0;

            cout << "Enter Client ID: ";
            cin >> clientID;
            cin.ignore(1000, '\n');

            if (searchclient(clientroot, clientID)) {
                cout << "Client ID already exists.\n";
                break;
            }

            if (isclientExist(clientID)) {
                break;
            }

            cout << "Enter Client Name: ";
            getline(cin, clientName);

            if (clientName.empty()) {
                cout << "Client name cannot be empty.\n";
                break;
            }

            cout << "\nChoose a Nutrition Plan:\n";
            cout << "1. Weight Loss Plan (1500 Calories)\n";
            cout << "2. Weight Maintenance Plan (2000 Calories)\n";
            cout << "3. Weight Gain Plan (2500 Calories)\n";
            cout << "Enter your choice: ";
            cin >> planChoice;
            cin.ignore(1000, '\n');

            if (planChoice < 1 || planChoice > 3) {
                cout << "Invalid Plan Choice!\n";
                break;
            }

            choosePlan(planChoice, planName, goal, calories);

            cout << "Enter Position: ";
            cin >> position;
            cin.ignore(1000, '\n');

            int length = 0;
            for (nutritionPlan* current = planHead; current != nullptr; current = current->next) {
                length++;
            }

            if (position < 1 || position > length + 1) {
                cout << "Invalid position.\n";
                break;
            }

            insertatposition(clientID, planName, position, calories, goal);

            clientroot = insertclient(clientroot, clientID, clientName);
            cout << "Client and plan added successfully at position " << position << ".\n";
            break;
        }

        case 4: {
            if (planHead == nullptr) {
                cout << "No clients found.\n";
                break;
            }

            int clientID = planHead->clientID;
            deleteatbeg();
            clientroot = deleteclient(clientroot, clientID);
            cout << "First client and plan deleted.\n";
            break;
        }

        case 5: {
            if (planHead == nullptr) {
                cout << "No clients found.\n";
                break;
            }

            nutritionPlan* current = planHead;
            while (current->next != nullptr) {
                current = current->next;
            }

            int clientID = current->clientID;
            deleteatend();
            clientroot = deleteclient(clientroot, clientID);
            cout << "Last client and plan deleted.\n";
            break;
        }

        case 6: {
            if (planHead == nullptr) {
                cout << "No clients found.\n";
                break;
            }

            int position;
            cout << "Enter position to delete: ";
            cin >> position;
            cin.ignore(1000, '\n');

            int length = 0;
            for (nutritionPlan* current = planHead; current != nullptr; current = current->next) {
                length++;
            }

            if (position < 1 || position > length) {
                cout << "Invalid position.\n";
                break;
            }

            nutritionPlan* current = planHead;
            for (int i = 1; i < position; i++) {
                current = current->next;
            }

            int clientID = current->clientID;
            deletenode(position);
            clientroot = deleteclient(clientroot, clientID);
            cout << "Client and plan at position deleted.\n";
            break;
        }

        case 7: {
            int id;
            cout << "Enter Client ID to search: ";
            cin >> id;
            cin.ignore(1000, '\n');

            if (search(id)) {
                cout << "Client Found!\n";

                clientnode* found = findclient(clientroot, id);
                if (found != nullptr) {
                    cout << "Name: " << found->clientName << "\n";
                }
            }
            else {
                cout << "Client Not Found!\n";
            }
            break;
        }

        case 8: {
            if (planHead == nullptr) {
                cout << "No clients or plans found.\n";
                break;
            }

            cout << "All Clients + Plans:\n";
            for (nutritionPlan* current = planHead; current != nullptr; current = current->next) {
                clientnode* client = findclient(clientroot, current->clientID);

                cout << "\n--------------------\n";
                cout << "Client ID: " << current->clientID << "\n";
                cout << "Client Name: ";
                if (client != nullptr) {
                    cout << client->clientName << "\n";
                }
                else {
                    cout << "Unknown\n";
                }
                cout << "Plan Name: " << current->planName << "\n";
                cout << "Calories: " << current->calories << "\n";
                cout << "Goal: " << current->goal << "\n";
            }
            cout << "\n";
            break;
        }

        case 9:
            STupdateplans();
            break;

        case 10:
            STdisplaytop();
            break;

        case 11:
            STDisplayconsulationUPDATES();
            break;

        case 12:
            STUndoLatestAdjustment();
            break;

        case 13:
            cout << "Updates: " << stackSize() << "\n";
            break;

        case 14:
            if (STisempty())
                cout << "Updates list is empty.\n";
            else
                cout << "Updates list is not empty.\n";
            break;

        case 15: {
            QFollowUpRequest f = readFollowUp();

            clientnode* foundClient = findclient(clientroot, f.clientId);
            if (foundClient == nullptr) {
                cout << "Client not found. Add the client first.\n";
                break;
            }

            f.clientName = foundClient->clientName;
            followUpQueue.Qenqueue(f);
            break;
        }

        case 16:
            followUpQueue.Qdequeue();
            break;

        case 17:
            followUpQueue.Qfront();
            break;

        case 18:
            cout << "Follow Ups: " << followUpQueue.Qsize() << "\n";
            break;

        case 19:
            if (followUpQueue.QisEmpty())
                cout << "Follow Ups list is empty.\n";
            else
                cout << "Follow Ups list is not empty.\n";
            break;

        case 20:
            followUpQueue.display();
            break;

        default:
            cout << "Invalid choice!\n";
            break;
        }

        cout << "\nPress Enter to return to the menu...";
        cin.get();
    }

    destroyTree(clientroot);
    return 0;
}
