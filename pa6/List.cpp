/*
List.c
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA6
*/


#include <sstream>
#include <stdexcept>
#include "List.h"


List::Node::Node(ListElement x){
   data = x;
   next = nullptr;
   prev = nullptr;
}

//constructor
List::List(){
    frontDummy = new Node(0);
    backDummy = new Node(0);

    frontDummy->next = backDummy;
    backDummy->prev = frontDummy;

    beforeCursor = frontDummy;
    afterCursor = backDummy;
    pos_cursor = 0;
    num_elements = 0;
}


//copy consgtructor
List::List(const List& L){
    frontDummy = new Node(0);
    backDummy = new Node(0);

    frontDummy->next = backDummy;
    backDummy->prev = frontDummy;
    beforeCursor = frontDummy;
    afterCursor = backDummy;
    pos_cursor = 0;
    num_elements = 0;


    Node* temp = L.frontDummy->next;

    while(temp != L.backDummy){
        insertBefore(temp->data);
        temp = temp->next;
    }
    
    moveFront(); //cursor at front
    //put cursor in same position as L
    for(int i = 0; i < L.position(); i++){
        moveNext();
    }
}

//destructor
List::~List(){
    clear();
    delete frontDummy;
    delete backDummy;
    frontDummy = nullptr;
    backDummy = nullptr;
    beforeCursor = nullptr;
    afterCursor = nullptr;
    pos_cursor = 0;
    num_elements = 0;
}



   // Access functions --------------------------------------------------------


int List::length() const{
    return num_elements;
   }


   // front()
   // Returns the front element in this List.
   // pre: length()>0   
ListElement List::front() const{
    if(length() <= 0){
        throw std::length_error("List: front(): empty List");
    }
    return frontDummy->next->data;

}

ListElement List::back() const{
    if(length() <= 0){
        throw std::length_error("List: back(): empty List");
    }
    return backDummy->prev->data;
}


   // position()
   // Returns the position of cursor in this List: 0 <= position() <= length().
int List::position() const{
    return pos_cursor;
}


  // peekNext()
   // Returns the element after the cursor.
   // pre: position()<length()

ListElement List::peekNext() const{
    if(position() >= length()){
        throw std::range_error("List: peekNext(): cursor at end of List");
    }
    return afterCursor->data;
}

ListElement List::peekPrev() const{
    if(position() <= 0){
        throw std::range_error("List: peekPrev(): cursor at beginning of List");
    }
    return beforeCursor->data;
}


  // Manipulation procedures -------------------------------------------------

   // clear()
   // Deletes all elements in this List, setting it to the empty state.
void List::clear(){
    moveFront();
    while(length() > 0){
        eraseAfter();
    }
}




 // moveFront()
   // Moves cursor to position 0 in this List.
void List::moveFront(){
    beforeCursor = frontDummy;
    afterCursor = frontDummy->next;
    pos_cursor = 0;
}


   // moveBack()
   // Moves cursor to position length() in this List.
void List::moveBack(){
    afterCursor = backDummy;
    beforeCursor = backDummy->prev;
    pos_cursor = num_elements;

}


   // moveNext()
   // Advances cursor to next higher position. Returns the List element that
   // was passed over. 
   // pre: position()<length() 
ListElement List::moveNext(){
    if(position() >= length()){
        throw std::range_error("List: moveNext(): cursor at end of List");
    }
    beforeCursor = afterCursor;
    afterCursor = afterCursor->next;
    pos_cursor++;
    return beforeCursor->data;
}

ListElement List::movePrev(){
    if(position() <= 0){
        throw std::range_error("List: movePrev(): cursor at beginning of List");
    }
    afterCursor = beforeCursor;
    beforeCursor = beforeCursor->prev;
    pos_cursor--;
    return afterCursor->data;
}

void List::insertAfter(ListElement x){
    Node* N = new Node(x);
    N->prev = beforeCursor;
    N->next = afterCursor;
    beforeCursor->next = N;
    afterCursor->prev = N;

    afterCursor = N; //new node becomes first element after cursor
    num_elements++;
}

void List::insertBefore(ListElement x){

    Node* N = new Node(x);
    N->prev =beforeCursor;
    N->next = afterCursor;
    beforeCursor->next = N;
    afterCursor->prev = N;
    beforeCursor = N; //new node becomes first element before cursor
    num_elements++;
    pos_cursor++;
}

   // setAfter()
   // Overwrites the List element after the cursor with x.
   // pre: position()<length()

void List::setAfter(ListElement x){
    if(position() >= length()){
        throw std::range_error("List: setAfter(): cursor at end of List");
    }
    afterCursor->data = x;
}

void List::setBefore(ListElement x){
    if(position() <= 0){
        throw std::range_error("List: setBefore(): cursor at beginning of List");
    }
    beforeCursor->data = x;
}



   // eraseAfter()
   // Deletes element after cursor.
   // pre: position()<length()
   void List::eraseAfter(){
    if(position() >= length()){
        throw std::range_error("List: eraseAfter(): cursor at back");
    }
    Node* temp = afterCursor;

    beforeCursor->next = temp->next;
    temp->next->prev = beforeCursor;
    afterCursor = temp->next;

    delete temp;
    num_elements--;
   }

void List::eraseBefore(){
    if(position() <= 0){
        throw std::range_error("List: eraseBefore(): cursor at front");
    }
    Node* temp = beforeCursor;
    afterCursor->prev = temp->prev;
    temp->prev->next = afterCursor;

    beforeCursor = temp->prev;
    pos_cursor--;
    num_elements--;
    delete temp;

}



   // Other Functions ---------------------------------------------------------

   // findNext()
   // Starting from the current cursor position, performs a linear search (in 
   // the direction front-to-back) for the first occurrence of element x. If x
   // is found, places the cursor immediately after the found element, then 
   // returns the final cursor position. If x is not found, places the cursor 
   // at position length(), and returns -1. 
int List::findNext(ListElement x){
    while(position() < length()){
        if(peekNext() == x){
            moveNext();
            return position();
        }
        moveNext();
    }
    moveBack();
    return -1;
   }

int List::findPrev(ListElement x){
    while(position() > 0){
        if(peekPrev() == x){
            movePrev();
            return position();
        }
        movePrev();
    }
    moveFront();
    return -1;
}

   // cleanup()
   // Removes any repeated elements in this List, leaving only unique elements.
   // The order of the remaining elements is obtained by retaining the frontmost 
   // occurrance of each element, and removing all other occurances. The cursor 
   // is not moved with respect to the retained elements, i.e. it lies between 
   // the same two retained elements that it did before cleanup() was called.

void List::cleanup(){

    Node* x = frontDummy->next;
    int pos = 0;

    while(x != backDummy){
        Node* y = x->next;
        int y_pos = pos + 1;

        while(y != backDummy){
            if(x->data == y->data){ //duplicate found, delete y
                Node *temp = y;
                y = y->next;

                if(y_pos < pos_cursor){ //deleted node is before cursor, update pos_cursor
                    pos_cursor--;
                }
                if(temp == afterCursor){ // deleted node is after right after cursor,move afterCursor forward
                    afterCursor = temp->next;
                }
                if(temp == beforeCursor){ //deleted node is before cursor, move beforeCursor backward
                    beforeCursor = temp->prev;
                }

                
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;
                delete temp;
                num_elements--;
            }
            else{
                y = y->next;
                y_pos++;
            }
        }
        x = x->next;
        pos++;
    }


}


List List::concat(const List& L) const{
    List newList;
    
    for(Node* N = this->frontDummy->next; N != this->backDummy; N = N->next){
        newList.insertBefore(N->data); //copy everything from this 
    }

    for(Node* N = L.frontDummy->next; N != L.backDummy; N = N->next){
        newList.insertBefore(N->data); // copy everything from L
    }

    newList.moveFront(); //cursor at front
    return newList;
}

std::string List::to_string() const{
    std::string s = "(";
    Node* N = frontDummy->next;
    while(N != backDummy){
        s += std::to_string(N->data);
        if(N->next != backDummy){
            s += ",";
        }
        N = N->next;
    }
    s += ")";
    return s;
}

bool List::equals(const List& R) const{
    if(this->length() != R.length()) return false;

    Node* A = this->frontDummy->next;
    Node* B = R.frontDummy->next;

    while(A != this->backDummy && B != R.backDummy){
        if(A->data != B->data) return false;
        A = A->next;
        B = B->next;
    }
    return true;
}

   // Overriden Operators -----------------------------------------------------
   
   // operator<<()
   // Inserts string representation of L into stream.
   std::ostream& operator<<( std::ostream& stream, const List& L ){
    return stream << L.to_string();
   }

   bool operator==( const List& A, const List& B ){
    return A.equals(B);
   }

      // operator=()
   // Overwrites the state of this List with state of L.
   List& List::operator=( const List& L ){
    if(this != &L){
        List temp = L; //copy constructor
        std::swap(frontDummy, temp.frontDummy);
        std::swap(backDummy, temp.backDummy);
        std::swap(beforeCursor, temp.beforeCursor);
        std::swap(afterCursor, temp.afterCursor);
        std::swap(pos_cursor, temp.pos_cursor);
        std::swap(num_elements, temp.num_elements);
    }
    return *this;
   }

   