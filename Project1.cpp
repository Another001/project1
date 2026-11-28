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
	}
	
	void addNode(int id, string name, int parentId){
		if(this->headNode == nullptr){
			this->headNode = new Agency(id, name);
			return;
		}
		Agency* parentNode = this->findNode(parentId);
		if(parentNode == nullptr){
			cout << "The parent node is not exist" << endl;
			return;
		}
		if(parentNode->leftChild == nullptr){
			parentNode->leftChild = new Agency(id, name);
			return;
		}
		if(parentNode->rightChild == nullptr){
			parentNode->rightChild = new Agency(id, name);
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
				this->headNode == nullptr;
			}
			else if(parentNode->leftChild == delNode){
				parentNode->leftChild == nullptr;
			}
			else if(parentNode->rightChild == delNode){
				parentNode->rightChild == nullptr;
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
				this->headNode == delNode->leftChild;
			}
			else if(parentNode->leftChild == delNode){
				parentNode->leftChild == delNode->leftChild;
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
			Agency* parentNode = delNode->parent;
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
	
	//Private
    void printTree(Agency* node, string prefix = "", bool isLeft = true) {
        if (node == nullptr) return;
        cout << prefix;

        if (prefix != "") {
            cout << (isLeft ? "|-- " : "\\-- ");
        }

        cout << "[" << node->id << "] "
             << node->name
             << " (Revenue: " << node->lastRevenue << ")"
             << "\n";

        string childPrefix = prefix;

        if (prefix != "") {
            childPrefix += (isLeft ? "|   " : "    ");
        }

        if (node->leftChild != nullptr) {
            printTree(node->leftChild, childPrefix, true);
        }

        if (node->rightChild != nullptr) {
            printTree(node->rightChild, childPrefix, false);
        }
    }

    void printTree() {
        if (this->headNode == nullptr) {
            cout << "Company is empty" << endl;
            return;
        }
        printTree(this->headNode, "", true);
    }
};

int main(){
	string command;
	
	return 0;
}