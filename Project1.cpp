#include<iostream>
#include<string>
#include<stack>
#include<fstream>
#include<sstream>
#include<map>

using namespace std;

struct Agency{
	int id;
	string name;
	long long sales;
	long long commission;
	Agency* leftChild;
	Agency* rightChild;
	Agency* parent;
	
	Agency(int id, string name){
		this->id = id;
		this->name = name;
		this->sales = 0;
		this->commission = 0;
		this->leftChild = nullptr;
		this->rightChild = nullptr;
		this->parent = nullptr;
	}
	
	void saveNode(ofstream& file) {
	    int parentId = this->parent ? this->parent->id : -1;
	    int leftId = this->leftChild ? this->leftChild->id : -1;
	    int rightId = this->rightChild ? this->rightChild->id : -1;
	    file << this->id << "|"
	         << this->name << "|"
	         << parentId << "|"
	         << leftId << "|"
	         << rightId << "|"
	         << this->sales << "\n";
	}
};

struct Company{
	Agency* headNode;
	
	Company(){
		this->headNode = nullptr;
	}
	
	Company(int headId, string headName){
		Agency* newAgency = new Agency(headId, headName);
		this->headNode = newAgency;
	}
	
	Agency* findNode(int id){
		if(headNode == nullptr){
			return nullptr;
		}
		stack<Agency*> st;
		st.push(headNode);
		while(!st.empty()){
			Agency* tempNode = st.top();
			st.pop();
			if(tempNode->id == id){
				return tempNode;
			}
			if(tempNode->leftChild != nullptr){
				st.push(tempNode->leftChild);
			}
			if(tempNode->rightChild != nullptr){
				st.push(tempNode->rightChild);
			}
		}
		return nullptr;
	}
	
	void addNode(int id, string name, int parentId){
		if(this->headNode == nullptr){
			this->headNode = new Agency(id, name);
			return;
		}
		if(this->findNode(id) != nullptr){
			cout << "The id is already exist" << endl;
			return;
		}
		Agency* parentNode = this->findNode(parentId);
		if(parentNode == nullptr){
			cout << "The parent node is not exist" << endl;
			return;
		}
		if(parentNode->leftChild == nullptr){
			parentNode->leftChild = new Agency(id, name);
			parentNode->leftChild->parent = parentNode;
			return;
		}
		if(parentNode->rightChild == nullptr){
			parentNode->rightChild = new Agency(id, name);
			parentNode->rightChild->parent = parentNode;
			return;
		}
		Agency* tempNode = parentNode->leftChild->sales + parentNode->leftChild->commission > parentNode->rightChild->sales + parentNode->rightChild->commission
						   ? parentNode->leftChild
						   : parentNode->rightChild;
		addNode(id, name, tempNode->id);
	}
	
	//Add sales for agency
	bool addSales(int id, long long amount){
		Agency* node = this->findNode(id);
		if(node == nullptr){
			return false;
		}
		node->sales = amount;
		this->calcCommission();
		return true;
	}
	
	//Calculate commission
	long long calcCommissionNode(Agency* node){
		if(node == nullptr) return 0;
		long long leftCommission = 0;
		long long rightCommission = 0;
		if(node->leftChild != nullptr){
			calcCommissionNode(node->leftChild);
			leftCommission = node->leftChild->sales + node->leftChild->commission;
		}
		if(node->rightChild != nullptr){
			calcCommissionNode(node->rightChild);
			rightCommission = node->rightChild->sales + node->rightChild->commission;
		}
		if(node->leftChild != nullptr && node->rightChild != nullptr){
			long long mx = max(leftCommission, rightCommission);
			long long mn = min(leftCommission, rightCommission);
			//Lech: nhanh yeu < 90% nhanh manh (mn*10 < mx*9) => chi an hoa hong nhanh yeu
			if(mx * 9 > mn * 10){
				node->commission = mn / 10;
			}
			else{
				node->commission = (leftCommission + rightCommission) / 10;
			}
		}
		else{
			//Chi co 1 nhanh (hoac la) => an 10% nhanh do
			node->commission = (leftCommission + rightCommission) / 10;
		}
		return node->commission;
	}
	
	//Calculate in Company
	void calcCommission(){
		calcCommissionNode(this->headNode);
	}
	
	void removeNode(int id, Agency* removeNode){
		Agency* delNode = removeNode;
		if(removeNode == nullptr){
			delNode = this->findNode(id);	
		}
		if(delNode == nullptr){
			cout << "The id is not exist" << endl;
			return;
		}
		//If delNode has no child
		if(delNode->leftChild == nullptr && delNode->rightChild == nullptr){
			//Find parent node to assign new node
			Agency* parentNode = delNode->parent;
			//If this node is headNode
			if(parentNode == nullptr){
				this->headNode = nullptr;
			}
			else if(parentNode->leftChild == delNode){
				parentNode->leftChild = nullptr;
			}
			else if(parentNode->rightChild == delNode){
				parentNode->rightChild = nullptr;
			}
			delete delNode;
			return;
		}
		//If delNode has no leftChild
		if(delNode->leftChild == nullptr){
			Agency* parentNode = delNode->parent;
			//If this node is headNode
			if(parentNode == nullptr){
				//Assign rightChild to headNode
				this->headNode = delNode->rightChild;
				this->headNode->parent = nullptr;
			}
			else if(parentNode->leftChild == delNode){
				parentNode->leftChild = delNode->rightChild;
				delNode->rightChild->parent = parentNode;
			}
			else if(parentNode->rightChild == delNode){
				parentNode->rightChild = delNode->rightChild;
				delNode->rightChild->parent = parentNode;
			}
			delete delNode;
			return;
		}
		//If delNode has no rightChild
		if(delNode->rightChild == nullptr){
			Agency* parentNode = delNode->parent;
			//If this node is headNode
			if(parentNode == nullptr){
				this->headNode = delNode->leftChild;
				this->headNode->parent = nullptr;
			}
			else if(parentNode->leftChild == delNode){
				parentNode->leftChild = delNode->leftChild;
				delNode->leftChild->parent = parentNode;
			}
			else if(parentNode->rightChild == delNode){
				parentNode->rightChild = delNode->leftChild;
				delNode->leftChild->parent = parentNode;
			}
			delete delNode;
			return;
		}
		//If delNode has fully children
		else{
			//This is childNode will become the new delNode
			Agency* newNode = (delNode->leftChild->sales + delNode->leftChild->commission)
							  > (delNode->rightChild->sales + delNode->rightChild->commission)
							  ? delNode->leftChild
							  : delNode->rightChild;
			//Copy the information the childNode to the removeNode
			delNode->id = newNode->id;
			delNode->name = newNode->name;
			this->removeNode(-1, newNode);
		}
	}
	
	//Function save
	void saveCompany() {
	    ofstream file("data.txt");
	    if (!file.is_open()) {
	        cout << "Cannot open file";
	        return;
	    }
	    if(this->headNode == nullptr){
	    	return;
	    }
		
		this->headNode->saveNode(file);
		
		stack<Agency*> st;
		st.push(this->headNode);
	    while(!st.empty()){
	    	Agency* tempNode = st.top();
	    	st.pop();
	    	if(tempNode == nullptr){
	    		continue;
			}
			if(tempNode->leftChild != nullptr){
				tempNode->leftChild->saveNode(file);
				st.push(tempNode->leftChild);
			}
			if(tempNode->rightChild != nullptr){
				tempNode->rightChild->saveNode(file);
				st.push(tempNode->rightChild);
			}
		}
	    file.close();
	}
	
	void freeTree(Agency* node){
		if(node == nullptr) return;
		freeTree(node->leftChild);
		freeTree(node->rightChild);
		delete node;
	}
	
	//Read data from file .txt
	void loadCompany(string fileName = "data.txt"){
		ifstream file(fileName);
		if(!file.is_open()){
			cout << "Cannot open file" << endl;
			return;
		}
		
		//Luu tam tung dong doc duoc theo id
		struct Record{
			int id, parentId, leftId, rightId;
			string name;
			long long sales;
		};
		map<int, Record> records;
		
		string line;
		while(getline(file, line)){
			//Bo ky tu '\r' cua file Windows
			if(!line.empty() && line.back() == '\r') line.pop_back();
			if(line.empty()) continue;
			
			try{
				stringstream ss(line);
				string field;
				Record r;
				getline(ss, field, '|');  r.id = stoi(field);
				getline(ss, r.name, '|');
				getline(ss, field, '|');  r.parentId = stoi(field);
				getline(ss, field, '|');  r.leftId = stoi(field);
				getline(ss, field, '|');  r.rightId = stoi(field);
				getline(ss, field, '|');  r.sales = stoll(field);
				records[r.id] = r;
			}
			catch(...){
				cout << "Skip this line: " << line << endl;
			}
		}
		file.close();

		freeTree(this->headNode);
		this->headNode = nullptr;
		
		//Phase 1: Create node
		map<int, Agency*> nodes;
		for(auto& p : records){
			Agency* node = new Agency(p.second.id, p.second.name);
			node->sales = p.second.sales;
			nodes[p.second.id] = node;
		}
		
		//Phase 2: Assign childNode, parent
		for(auto& p : records){
			Agency* node = nodes[p.second.id];
			if(p.second.leftId  != -1) node->leftChild  = nodes[p.second.leftId];
			if(p.second.rightId != -1) node->rightChild = nodes[p.second.rightId];
			if(p.second.parentId != -1) node->parent    = nodes[p.second.parentId];
		}
		
		//Phase 3: Find headNode
		map<int, bool> isChild;
		for(auto& p : records){
			if(p.second.leftId  != -1) isChild[p.second.leftId]  = true;
			if(p.second.rightId != -1) isChild[p.second.rightId] = true;
		}
		for(auto& p : records){
			if(!isChild[p.second.id]){
				this->headNode = nodes[p.second.id];
				break;
			}
		}
		this->calcCommission();
	}
	
	//Private
    void printTree(Agency* node, string prefix, bool isLast, bool isRoot) {
        if (node == nullptr) return;

        //In dau noi: node goc khong co, cac node khac dung |-- hoac \--
        if (!isRoot) {
            cout << prefix << (isLast ? "\\-- " : "|-- ");
        }

        cout << "[" << node->id << "] "
             << node->name
             << " (Sales: " << node->sales
             << ", Commission: " << node->commission << ")"
             << "\n";

        //Tien to cho cac con: goc khong them, node khac them |   hoac 4 dau cach
        string childPrefix = prefix;
        if (!isRoot) {
            childPrefix += (isLast ? "    " : "|   ");
        }

        if (node->leftChild != nullptr) {
            //leftChild la con cuoi neu khong co rightChild
            printTree(node->leftChild, childPrefix, node->rightChild == nullptr, false);
        }

        if (node->rightChild != nullptr) {
            printTree(node->rightChild, childPrefix, true, false);
        }
    }

    void printTree() {
        if (this->headNode == nullptr) {
            cout << "Company is empty" << endl;
            return;
        }
        printTree(this->headNode, "", true, true);
    }
};

int main(){
	Company company;
	string command;
	
	while(true){
		cout << "> ";
		if(!(cin >> command)){
			break;
		}
		
		if(command == "exit"){
			break;
		}
		else if(command == "help"){
			cout << "Commands:" << endl;
			cout << "  loadCompany                     - doc du lieu tu data.txt" << endl;
			cout << "  saveCompany                     - luu du lieu ra data.txt" << endl;
			cout << "  printCompany                    - in toan bo cay" << endl;
			cout << "  addCompany <id> <parentId> <name> - them agency" << endl;
			cout << "  addSales <id> <amount>          - dat tien hang ban duoc (ghi de)" << endl;
			cout << "  removeCompany <id>              - xoa agency" << endl;
			cout << "  findCompany <id>                - tim agency theo id" << endl;
			cout << "  exit                            - thoat chuong trinh" << endl;
		}
		else if(command == "loadCompany"){
			company.loadCompany();
		}
		else if(command == "saveCompany"){
			company.saveCompany();
		}
		else if(command == "printCompany"){
			company.printTree();
		}
		else if(command == "addCompany"){
			int id, parentId;
			cin >> id >> parentId;
			string name;
			getline(cin >> ws, name);
			company.addNode(id, name, parentId);
		}
		else if(command == "addSales"){
			string idStr, amountStr;
			cin >> idStr >> amountStr;

			int id = 0;
			long long amount = 0;
			bool ok = true;
			try{
				size_t posId = 0;
				id = stoi(idStr, &posId);
				if(posId != idStr.size()) ok = false;
			}
			catch(...){
				ok = false;
			}
			try{
				size_t posAmt = 0;
				amount = stoll(amountStr, &posAmt);
				if(posAmt != amountStr.size()) ok = false;
			}
			catch(...){
				ok = false;
			}

			if(!ok){
				cout << "Invalid input (id, amount must be integers)" << endl;
			}
			else if(amount < 0){
				cout << "Amount must be >= 0" << endl;
			}
			else if(!company.addSales(id, amount)){
				cout << "The id is not exist" << endl;
			}
			else{
				Agency* node = company.findNode(id);
				cout << "[" << node->id << "] " << node->name
				     << ": sales = " << node->sales << endl;
			}
		}
		else if(command == "removeCompany"){
			int id;
			cin >> id;
			company.removeNode(id, nullptr);
		}
		else if(command == "findCompany"){
			int id;
			cin >> id;
			Agency* node = company.findNode(id);
			if(node != nullptr){
				cout << "[" << node->id << "] " << node->name
				     << " (Sales: " << node->sales
				     << ", Commission: " << node->commission << ")" << endl;
			}
			else{
				cout << "The id is not exist" << endl;
			}
		}
		else{
			cout << "Unknown command, type 'help' for the list" << endl;
		}
	}
	
	return 0;
}