#ifndef RECCHECK
//if you want to add any #includes like <iostream> you must do them here (before the next endif)

#endif

#include "equal-paths.h"
using namespace std;


// You may add any prototypes of helper functions here



bool equalPaths(Node * root)
{
    // Add your code below

    //base cases

    //root is NULL
    if (root == nullptr){
      return true;
    }
    //leaf node
    if ( root -> right == nullptr && root -> left == nullptr){
      return true;
    }
    bool allEqual = true;
    pathLength( root, allEqual);
    // int right_length = pathLength( root -> right, allEqual);

    // if (left_length == -1 || right_length == -1){
    //   return false;
    // }

    return allEqual;
}

int pathLength(Node * node, bool& allEqual){
    
    //base case
    if (node == nullptr){
      //no root
      return 0;
    }
    if (node -> right == nullptr && node -> left == nullptr){ 
      //only root
      return 1;
    }
  
    int left_L = pathLength(node -> left, allEqual);
    int right_L = pathLength(node -> right, allEqual);

    //left node and right node is NOT NULL
    if( node -> left != nullptr && node -> right != nullptr){
      if(allEqual && left_L != right_L){
        //at current node length is diff
        allEqual = 0;

      }
      return 1 + right_L;
    }
    //only 1 is not nullptr
    else if( node -> left != nullptr){
      return 1 + left_L;
    }
    else{
      return 1 + right_L;
    } 


    //keep -1 moving
    // if(left_L == -1 || right_L == -1){
    //   return -1;
    // }
    //identify if path is uneven
    // if(left_L != right_L){
    //   return -1;
    // }

    // return right_L + 1;

}

