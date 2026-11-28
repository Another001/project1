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
	long long lastRevenue;
	Agency* leftChild;
	Agency* rightChild;
	Agency* parent;
	
	Agency(int id, string name){
		this->id = id;
		this->name = name;
		this->lastRevenue = 0;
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
	         << this->lastRevenue << "\n";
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
			cout << "The id is not exist" << endl;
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
		Agency* tempNode = parentNode->leftChild->lastRevenue > parentNode->rightChild->lastRevenue
						   ? parentNode->leftChild
						   : parentNode->rightChild;
		addNode(id, name, tempNode->id);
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
			Agency* newNode = delNode->leftChild->lastRevenue > delNode->rightChild->lastRevenue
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
	
	//Giai phong toan bo cay (dung truoc khi nap cay moi)
	void freeTree(Agency* node){
		if(node == nullptr) return;
		freeTree(node->leftChild);
		freeTree(node->rightChild);
		delete node;
	}
	
	//Doc du lieu tu file, thay the toan bo cay hien tai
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
			long long lastRevenue;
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
				getline(ss, field, '|');  r.lastRevenue = stoll(field);
				records[r.id] = r;
			}
			catch(...){
				cout << "Bo qua dong sai dinh dang: " << line << endl;
			}
		}
		file.close();
		
		//Xoa cay cu truoc khi nap
		freeTree(this->headNode);
		this->headNode = nullptr;
		
		//Luot 1: tao tat ca cac node
		map<int, Agency*> nodes;
		for(auto& p : records){
			Agency* node = new Agency(p.second.id, p.second.name);
			node->lastRevenue = p.second.lastRevenue;
			nodes[p.second.id] = node;
		}
		
		//Luot 2: noi cac con tro cha/con theo id
		for(auto& p : records){
			Agency* node = nodes[p.second.id];
			if(p.second.leftId  != -1) node->leftChild  = nodes[p.second.leftId];
			if(p.second.rightId != -1) node->rightChild = nodes[p.second.rightId];
			if(p.second.parentId != -1) node->parent    = nodes[p.second.parentId];
		}
		
		//Xac dinh node goc: node khong bi node nao tro toi lam con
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
             << " (Revenue: " << node->lastRevenue << ")"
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
				     << " (Revenue: " << node->lastRevenue << ")" << endl;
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