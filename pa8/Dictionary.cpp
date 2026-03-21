
/*
Dictionary.c
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA8
*/

#include "Dictionary.h"
#include <stdexcept>
#include <sstream>

#define RED 0
#define BLACK 1


    Dictionary::Node::Node(keyType k, valType v){
      key = k;
      val = v;
      parent = nullptr;
      left = nullptr;
      right = nullptr;
      color = BLACK;
    }

   // Helper Functions (Optional) ---------------------------------------------


   void Dictionary::inOrderString(std::string& s, Node* R) const{
        if(R != nil){
            inOrderString(s, R->left);
            s += R->key + " : " +std::to_string(R->val) + "\n";
        
            inOrderString(s, R->right);
        }
   }


    void Dictionary::preOrderString(std::string& s, Node* R) const{
        if(R != nil){
            s += R->key;
            if(R->color == RED){
                s+=" (RED)";
            }
            s+= "\n";
            preOrderString(s, R->left);
            preOrderString(s, R->right);
     }
    }


   void Dictionary::BST_insert(Node* M){
        Node* x = root;
        Node* y = nil;

        while(x != nil){
          y = x;
            if(M->key == x->key){
                x->val = M->val;
                return;
            }
            if(M->key < x->key){
                x = x->left;
            }else{
                x = x->right;
            }
        }
        Node* Z = new Node(M->key, M->val);
        Z->parent = y;
        Z->left = nil;
        Z->right = nil;
        Z->color = M->color;
        if(y == nil){
            root = Z;
        }else if(Z->key < y->key){
           y->left = Z;
        }else{
           y->right = Z;
        }
        num_pairs++;

   }

   // preOrderCopy()
   // Recursively inserts a deep copy of the subtree rooted at R into this 
   // Dictionary. Recursion terminates at N.
   void Dictionary::preOrderCopy(Node* R, Node* N){
        if(R != N){
            BST_insert(R);
            preOrderCopy(R->left, N);
            preOrderCopy(R->right, N);
    }
   }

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



      // RBT Helper Functions (Optional) -----------------------------------------
   
   // LeftRotate()
    void Dictionary::LeftRotate(Node* N){
        Node* y = N->right;

        //setys left subtree into Ns right subtree
        N->right = y->left;

        if(y->left != nil){
           y->left->parent = N;
        }

        //linkys parent to N
       y->parent = N->parent;

        if(N->parent == nil){
            root = y;
        }
        else if (N == N->parent->left){
            N->parent->left = y;
        }
        else{
            N->parent->right = y;
    }
    //put N onys left

    y->left = N;
    N->parent = y;
   }

    void Dictionary::RightRotate(Node* N){
        Node*y = N->left;

        //setys right subtree into Ns left subtree
        N->left = y->right;

        if(y->right != nil){
           y->right->parent = N;
        }

        //linkys parent to N
       y->parent = N->parent;

        if(N->parent == nil){
            root = y;
        }
        else if (N == N->parent->right){
            N->parent->right = y;
        }
        else{
            N->parent->left = y;
    }
    //put N onys right

    y->right = N;
    N->parent = y;
   }


  // RB_InsertFixUP()
    void Dictionary::RB_InsertFixUp(Node* N){
        while(N->parent->color == RED){
            if(N->parent == N->parent->parent->left){
                Node*y = N->parent->parent->right;
                if(y->color == RED){ 
                    N->parent->color = BLACK;    //case 1 
                   y->color = BLACK;           // case 1
                    N->parent->parent->color = RED;     // case 1
                    N = N->parent->parent;
                }else{
                    if( N == N->parent->right){
                        N = N->parent;          // case 2
                        LeftRotate(N);          // case 2
                    }

                    N->parent->color = BLACK;         //case 3
                    N->parent->parent->color = RED; //case 3
                    RightRotate(N->parent->parent);   //case 3
                }
            }else{
                Node* y = N->parent->parent->left;
                if(y->color == RED){
                    N->parent->color = BLACK;       // case 4
                   y->color = BLACK;               // case 4
                    N->parent->parent->color = RED; // case 4
                    N = N->parent->parent;          // case 4
                }
                else{
                    if( N == N->parent->left){
                        N = N->parent;      //case 5
                        RightRotate(N);     //case 5
                    }
                    N->parent->color = BLACK;       // case 6
                    N->parent->parent->color = RED;        // case 6
                    LeftRotate(N->parent->parent);  // case 6

                }
            }
        }
        root->color = BLACK;
    }

    void Dictionary::RB_Transplant(Node* u, Node* v){
        if( u->parent == nil) {
            root = v;
        }
        else if( u == u->parent->left){
            u->parent->left = v;
        }
        else{
            u->parent->right = v;
        }
        v->parent = u->parent;
    }

    void Dictionary::RB_DeleteFixUp(Node* N){
        while( N != root && N->color == BLACK){
            if(N == N->parent->left){
                Node* w = N->parent->right;
                if(w->color == RED){
                    w->color = BLACK;       // case 1
                    N->parent->color = RED; // case 1
                    LeftRotate(N->parent);   // case 1
                    w = N->parent->right;   //case 1
                }
                if(w->left->color == BLACK && w->right->color == BLACK){
                    w->color = RED;         //case 2
                    N = N->parent;          //case 2
                }else{
                    if(w->right->color == BLACK){
                        w->left->color = BLACK; //case 3
                        w->color = RED;         //case 3
                        RightRotate(w);  //case 3
                        w = N->parent->right;   //case 3
                    }
                    w->color = N->parent->color;  // case 4
                    N->parent->color = BLACK;     // case 4
                    w->right->color = BLACK;      // case 4
                    LeftRotate(N->parent);        // case 4
                    N = root;                     // case 4
                }
            }else{
                Node* w = N->parent->left;
                if(w->color == RED){
                    w->color = BLACK;           //case 5
                    N->parent->color = RED;     //case 5
                    RightRotate(N->parent);     //case 5
                    w = N->parent->left;       //case 5
                }
                if(w->right->color == BLACK && w->left->color == BLACK){
                    w->color = RED;         //case 6
                    N = N->parent;          //case 6

                }else{
                    if(w->left->color == BLACK){
                        w->right->color = BLACK;    //case 7
                        w->color = RED;             //case 7
                        LeftRotate(w);              //case 7
                        w = N->parent->left;        //case 7
                    }
                    w->color = N->parent->color ; //case 8
                    N->parent->color = BLACK;     //case 8
                    w->left->color = BLACK;       //case 8
                    RightRotate(N->parent);       //case 8
                    N = root;
                }
            }
        }
        N->color = BLACK;
    }

    void Dictionary::RB_Delete(Node* N){
        Node* y = N;
        Node* x;
        int y_original_color = y->color;
        if(N->left == nil){
            x = N->right;
            RB_Transplant(N,N->right);
        }
        else if(N->right == nil){
            x = N->left;
            RB_Transplant(N,N->left);
        }
        else{
            y = findMin(N->right);
            y_original_color = y->color;
            x = y->right;
            if(y->parent == N){
                x->parent = y;
            }
            else{
                RB_Transplant(y,y->right);
                y->right = N->right;
                y->right->parent = y;
            }
            RB_Transplant(N,y);
            y->left = N->left;
            y->left->parent = y;
            y->color = N->color;
        }
        delete N;
        if(y_original_color == BLACK) RB_DeleteFixUp(x);

    }



   // Class Constructors & Destructors ----------------------------------------
   
   // Creates new Dictionary in the empty state. 
    Dictionary:: Dictionary(){
        nil = new Node("", 0);
        
        nil->parent = nil;
        nil->left = nil;
        nil->right = nil;
        nil->color = BLACK;

        root = nil;
        current = nil;
        num_pairs = 0;
    }

       // Copy constructor.
    Dictionary::Dictionary(const Dictionary& D){
        nil = new Node("", 0);
        nil->parent = nil;
        nil->left = nil;
        nil->right = nil;
        nil->color = BLACK;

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
        Z->color = RED;
        if(Y == nil){
            root = Z;
        }else if(k < Y->key){
            Y->left = Z;
        }else{
            Y->right = Z;
        }
        num_pairs++;
        RB_InsertFixUp(Z);
   }


    void Dictionary::remove(keyType k){
        Node* Z = search(root, k);
        if(Z == nil){
            throw std::logic_error("Dictionary: remove(): key \"" + k + "\" does not exist");
        }
        if(current == Z){
            current = nil;
        }
        
        RB_Delete(Z);
        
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
