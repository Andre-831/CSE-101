
/*
Dictionary.c
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA7
*/

#include "Dictionary.h"
#include <stdexcept>
#include <sstream>


    Dictionary::Node::Node(keyType k, valType v){
      key = k;
      val = v;
      parent = nullptr;
      left = nullptr;
      right = nullptr;
    }

   // inOrderString()
   // Appends a string representation of the tree rooted at R to string s. The
   // string appended consists of: "key : value \n" for each key-value pair in
   // tree R, arranged in order by keys.
   void Dictionary::inOrderString(std::string& s, Node* R) const{
    if(R != nil){
        inOrderString(s, R->left);
        s += R->key + " : " +std::to_string(R->val) + "\n";
        
        inOrderString(s, R->right);
    }

   }


   // preOrderString()
   // Appends a string representation of the tree rooted at R to s. The appended
   // string consists of keys only, separated by "\n", with the order determined
   // by a pre-order tree walk.
   void Dictionary::preOrderString(std::string& s, Node* R) const{
    if(R != nil){
        s += R->key +"\n";
        preOrderString(s, R->left);
        preOrderString(s, R->right);
    }
   }

   // preOrderCopy()
   // Recursively inserts a deep copy of the subtree rooted at R into this 
   // Dictionary. Recursion terminates at N.
   void Dictionary::preOrderCopy(Node* R, Node* N){
    if(R != N){
        setValue(R->key, R->val);
        preOrderCopy(R->left, N);
        preOrderCopy(R->right, N);
    }
   }

   // postOrderDelete()
   // Deletes all Nodes in the subtree rooted at R.
   void Dictionary::postOrderDelete(Node* R){
    if(R != nil){
        postOrderDelete(R->left);
        postOrderDelete(R->right);
        delete R;
    }
   }

    Dictionary::Node* Dictionary::search(Node* R, keyType k) const{
        if(R == nil || R->key == k){ 
            return R;
        }
        if( k < R->key){
            return search(R->left, k);
        }else{
            return search(R->right, k); 
        }
    }

    Dictionary::Node* Dictionary::findMin(Node* R){
        if(R == nil){
            return nil;
        }
        while(R->left != nil){
            R = R->left;
        }
        return R;
    }

    Dictionary::Node* Dictionary::findMax(Node* R){
        if( R == nil){
            return nil;
        }
        while(R->right != nil){
            R = R->right;
        }
        return R;
    }

    Dictionary::Node* Dictionary::findNext(Node* N){
        if(N->right != nil){
            return findMin(N->right);
        }
        if(N == nil){
            return nil;
        }

        Node* temp = N->parent;
        while(temp != nil && N == temp->right){
            N = temp;
            temp = temp->parent;
        }
        return temp;
    }


    Dictionary::Node* Dictionary::findPrev(Node* N){
        if(N->left != nil){
            return findMax(N->left);
        }
        if(N == nil){
            return nil;
        }

        Node* temp = N->parent;
        while(temp != nil && N == temp->left){
            N = temp;
            temp = temp->parent;
        }
        return temp;
    }



   // Class Constructors & Destructors ----------------------------------------
   
   // Creates new Dictionary in the empty state. 
   Dictionary::Dictionary(){
    nil = new Node("", 0);

    nil->parent = nil;
    nil->left = nil;
    nil->right = nil;

    root = nil;
    current = nil;
    num_pairs = 0;
   }
    
   Dictionary::Dictionary(const Dictionary& D){
        nil = new Node("", 0);
        nil->parent = nil;
        nil->left = nil;
        nil->right = nil;
        root = nil;
        current = nil;
        num_pairs = 0;

        //copy pairs from D
        preOrderCopy(D.root, D.nil);
   }

   Dictionary::~Dictionary(){
        postOrderDelete(root);
        delete nil;
   }

// Access functions --------------------------------------------------------

   // size()
   // Returns the size of this Dictionary.
   int Dictionary::size() const{
    return num_pairs;
   }

   bool Dictionary::contains(keyType k) const{
    return search(root, k) != nil;
   }

   valType& Dictionary::getValue(keyType k) const{
    Node* temp = search(root, k);
    if(temp == nil){
        throw std::logic_error("Dictionary: getValue(): key \"" + k + "\" does not exist");
    }
    return temp->val;
   }

   bool Dictionary::hasCurrent() const{
    return current != nil;
   }

   keyType Dictionary::currentKey() const{
        if(!(hasCurrent())){
            throw std::logic_error("Dictionary: currentKey(): current undefined");
        }
        return current->key;
   }

   valType& Dictionary::currentVal() const{
        if(!(hasCurrent())){
            throw std::logic_error("Dictionary: currentVal(): current undefined");
        }
        return current->val;
   }

     // Manipulation procedures -------------------------------------------------

   // clear()
   // Resets this Dictionary to the empty state, containing no pairs.
   void Dictionary::clear(){
        postOrderDelete(root);
        root = nil;
        current = nil;
        num_pairs = 0;

   }

   void Dictionary::setValue(keyType k, valType v){
        Node* X = root;
        Node* Y = nil;

        while(X != nil){
            Y = X;
            if(k == X->key){
                X->val = v;
                return;
            }
            if(k < X->key){
                X = X->left;
            }else{
                X = X->right;
            }
        }
        Node* Z = new Node(k, v);
        Z->parent = Y;
        Z->left = nil;
        Z->right = nil;
        if(Y == nil){
            root = Z;
        }else if(k < Y->key){
            Y->left = Z;
        }else{
            Y->right = Z;
        }
        num_pairs++;
   }



   void Dictionary::Transplant(Node* u, Node* v){
    if(u->parent == nil){
        root = v;
    }
    else if(u == u->parent->left){
        u->parent->left = v;
    }else{
        u->parent->right = v;
    }
    if(v != nil){
        v->parent = u->parent;
    }
   }
void Dictionary::remove(keyType k){
    Node* Z = search(root, k);
    if(Z == nil){
        throw std::logic_error("Dictionary: remove(): key \"" + k + "\" does not exist");
    }
    if(current == Z){
        current = nil;
    }
    
    if(Z->left == nil){
        Transplant(Z, Z->right);
        delete Z;
    }else if (Z->right == nil){
        Transplant(Z, Z->left);
        delete Z;
    } else{
        Node* Y = findMin(Z->right);
        if(Y->parent != Z){
            Transplant(Y, Y->right);
            Y->right = Z->right;
            Y->right->parent = Y;
        }
        Transplant(Z, Y);
        Y->left = Z->left;
        Y->left->parent = Y;
        delete Z;
    }
    
    num_pairs--;
    }

    void Dictionary::begin(){
        if(root != nil){
            current = findMin(root);
        }
    }

    void Dictionary::end(){
        if(root != nil){
            current = findMax(root);
        }
    }

    void Dictionary::next(){
        if(!hasCurrent()){
            throw std::logic_error("Dictionary: next(): current undefined");
        }
        current = findNext(current);
    }

    void Dictionary::prev(){
        if(!hasCurrent()){
            throw std::logic_error("Dictionary: prev(): current undefined");
        }
        current = findPrev(current);
    }


   // Other Functions ---------------------------------------------------------

   // to_string()
   // Returns a string representation of this Dictionary. Consecutive (key, value)
   // pairs are separated by a newline "\n" character, and the items key and value 
   // are separated by the sequence space-colon-space " : ". The pairs are arranged 
   // in order, as defined by the order operator <.
    std::string Dictionary::to_string() const{
        std::string s = "";
        inOrderString(s, root);
        return s;
   }

   std::string Dictionary::pre_string() const{
        std::string s = "";
        preOrderString(s, root);
        return s;
   }

   bool Dictionary::equals(const Dictionary& D) const{
    return D.to_string() == this->to_string();
   }


   // Overloaded Operators ----------------------------------------------------
   
   // operator<<()
   // Inserts string representation of Dictionary D into stream, as defined by
   // member function to_string().
    std::ostream& operator<<( std::ostream& stream, Dictionary& D ){
        stream << D.to_string();
        return stream;
    }

    bool operator==( const Dictionary& A, const Dictionary& B ){
        return A.equals(B);
    }

    Dictionary& Dictionary::operator=( const Dictionary& D ){
        if(this != &D){
            clear();
            preOrderCopy(D.root, D.nil);
        }
        return *this;
    }

