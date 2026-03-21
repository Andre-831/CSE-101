/*
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA1
*/

/****************************************************************************************
*  ListTest.c
*  Test client for List ADT
*****************************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "List.h"


List convolution(List A, List B){
   List C = newList();
   int a = length(A);
   int b = length(B);
   int i, n = a + b - 1;

   for( i = 0; i < n; i++ ){
      append(C, 0);
   }

   moveFront(C);
   for( moveFront(A); position(A) >= 0; moveNext(A) ){
      for( i = 0; i < position(A); i++ ){
         moveNext(C);
      }
      for( moveFront(B); position(B) >= 0; moveNext(B) ){
         set(C, get(C) + get(A)*get(B));
         moveNext(C);
      }
      moveFront(C);
   }

   return C;
}


void reverse(List L){
   moveBack(L);
   while( position(L) >= 0 ){
      insertAfter(L, front(L));
      deleteFront(L);
   }
}

int main(int argc, char* argv[]){
   int i;

   printf("ListClient tests from given example\n");

   
   int a = 6;
   int dataA[] = {3, 8, 12, -7, 0, 4};
   List A = newList();
   for( i = 0; i < a; i++ ) append(A, dataA[i]);

   int b = 4;
   int dataB[] = {5, 4, -2, -1};
   List B = newList();
   for( i = 0; i < b; i++ ) append(B, dataB[i]);

   List C = convolution(A, B);

   printList(stdout, A);
   printList(stdout, B);
   printList(stdout, C);
   printf("\n");

  
   List D = copyList(C);
   reverse(C);

   printList(stdout, C);
   printList(stdout, D);
   printf("\n");


   List E = join(C, D);
   printList(stdout, E);
   printf("\n");

  
   moveFront(E);
   while( position(E) <= length(E)/3 ){
      moveNext(E);
   }
   List F = split(E);

   printList(stdout, F);
   printList(stdout, E);
   printf("\n");

 
   printf("----more Tests----\n");

   List L = newList();

 
   append(L, 1);
   append(L, 2);
   append(L, 3);
   printf("After append 1,2,3:\n");
   printList(stdout, L);

 
   printf("length(L) = %d\n", length(L));
   printf("front(L)  = %d\n", front(L));
   printf("back(L)   = %d\n", back(L));


   moveFront(L);
   printf("cursor at front: pos=%d\n", position(L));
   if(position(L) >= 0) printf("get(L) = %d\n", get(L));


   moveNext(L);
   printf("after moveNext: pos=%d, get=%d\n", position(L), get(L));
   printf("testing movePrev from middle:\n"); // from pos 1 back to pos 0
   movePrev(L);
   printf("after moveNext: pos=%d, get=%d\n", position(L), get(L));

   printf("\nTesting moveNext() from middle:\n"); // from pos 0 to pos 1
   moveNext(L);
   printf("after moveNext: pos=%d, get=%d\n", position(L), get(L));

   if(position(L) >= 0) printf("get(L) = %d\n", get(L));


   printf("\nTesting moveNext() from middle to back:\n"); // pos 1 to pos 2
   moveNext(L);
   printf("pos=%d\n", position(L));
   if(position(L) >= 0) printf("get(L)=%d\n", get(L));

   printf("\nTesting moveNext() at back makes cursor undefined:\n"); // pos 2 to -1
   moveNext(L);
   printf("pos=%d\n", position(L));


   moveFront(L);
   set(L, 99);
   printf("after set at cursor (set to 99):\n");
   printList(stdout, L);

 
   insertBefore(L, 4);
   printf("after insertBefore(4):\n");
   printList(stdout, L);

 
   insertAfter(L, 77);
   printf("after insertAfter(77):\n");
   printList(stdout, L);


   deleteFront(L);
   printf("after deleteFront:\n");
   printList(stdout, L);


   deleteBack(L);
   printf("after deleteBack:\n");
   printList(stdout, L);


   moveFront(L);
   delete(L);
   printf("after delete(cursor):\n");
   printList(stdout, L);

  
   printf("\ntesting equals() false case:\n");
   List X = newList();
   append(X, 99);
   append(X, 78);

   printList(stdout, L);
   printList(stdout, X);
   printf("equals(L,X) = %s\n", equals(L, X) ? "true" : "false");


   printf("\ntesting equals() true case:\n");
   List Y = copyList(X);
   printList(stdout, X);
   printList(stdout, Y);
   printf("equals(X,Y) = %s\n", equals(X, Y) ? "true" : "false");


   printf("\nTesting clear():\n");
   clear(L);
   printList(stdout, L);
   printf("length(L) = %d\n", length(L));

   append(L, 123);
   printf("after append(123):\n");
   printList(stdout, L);

   // movePrev from front, cursor becomes undefined
   printf("\ntesting movePrev() and cursor becomes undefined:\n");
   moveFront(L);
   printf("at front: pos=%d\n", position(L));
   if(position(L) >= 0) printf("get(L) = %d\n", get(L));
   movePrev(L);
   printf("after movePrev at front: pos=%d\n", position(L));

   // moveNext from back, cursor becomes undefined
   printf("\nTesting moveNext() from back becomes undefined:\n");
   moveBack(L);
   printf("at back: pos=%d\n", position(L));
   if(position(L) >= 0) printf("get(L) = %d\n", get(L));
   moveNext(L);
   printf("after moveNext at back: pos=%d\n", position(L));


   printf("\nTesting prepend(-111):\n");
   prepend(L, -111);
   printList(stdout, L);


   printf("\nTesting moveBack():\n");
   moveBack(L);
   printf("Cursor at back: pos=%d\n", position(L));
   if(position(L) >= 0) printf("get(L) = %d\n", get(L));

 
   freeList(&A);
   freeList(&B);
   freeList(&C);
   freeList(&D);
   freeList(&E);
   freeList(&F);

   freeList(&L);
   freeList(&X);
   freeList(&Y);

   return EXIT_SUCCESS;
}
