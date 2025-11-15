#ifndef AVLBST_H
#define AVLBST_H

#include <iostream>
#include <exception>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include "bst.h"

struct KeyError { };

/**
* A special kind of node for an AVL tree, which adds the balance as a data member, plus
* other additional helper functions. You do NOT need to implement any functionality or
* add additional data members or helper functions.
*/
template <typename Key, typename Value>
class AVLNode : public Node<Key, Value>
{
public:
    // Constructor/destructor.
    AVLNode(const Key& key, const Value& value, AVLNode<Key, Value>* parent);
    virtual ~AVLNode();

    // Getter/setter for the node's height.
    int8_t getBalance() const;
    void setBalance (int8_t balance);
    void updateBalance(int8_t diff);

    // Getters for parent, left, and right. These need to be redefined since they
    // return pointers to AVLNodes - not plain Nodes. See the Node class in bst.h
    // for more information.
    virtual AVLNode<Key, Value>* getParent() const override;
    virtual AVLNode<Key, Value>* getLeft() const override;
    virtual AVLNode<Key, Value>* getRight() const override;

protected:
    int8_t balance_;    // effectively a signed char
};

/*
  -------------------------------------------------
  Begin implementations for the AVLNode class.
  -------------------------------------------------
*/

/**
* An explicit constructor to initialize the elements by calling the base class constructor
*/
template<class Key, class Value>
AVLNode<Key, Value>::AVLNode(const Key& key, const Value& value, AVLNode<Key, Value> *parent) :
    Node<Key, Value>(key, value, parent), balance_(0)
{

}

/**
* A destructor which does nothing.
*/
template<class Key, class Value>
AVLNode<Key, Value>::~AVLNode()
{

}

/**
* A getter for the balance of a AVLNode.
*/
template<class Key, class Value>
int8_t AVLNode<Key, Value>::getBalance() const
{
    return balance_;
}

/**
* A setter for the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::setBalance(int8_t balance)
{
    balance_ = balance;
}

/**
* Adds diff to the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::updateBalance(int8_t diff)
{
    balance_ += diff;
}

/**
* An overridden function for getting the parent since a static_cast is necessary to make sure
* that our node is a AVLNode.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getParent() const
{
    return static_cast<AVLNode<Key, Value>*>(this->parent_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getLeft() const
{
    return static_cast<AVLNode<Key, Value>*>(this->left_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getRight() const
{
    return static_cast<AVLNode<Key, Value>*>(this->right_);
}


/*
  -----------------------------------------------
  End implementations for the AVLNode class.
  -----------------------------------------------
*/


template <class Key, class Value>
class AVLTree : public BinarySearchTree<Key, Value>
{
public:
    virtual void insert (const std::pair<const Key, Value> &new_item); // TODO
    virtual void remove(const Key& key);  // TODO
protected:
    virtual void nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2);

    // Add helper functions here
    void insertHelp(AVLNode<Key, Value>* parent, AVLNode<Key, Value>* node);
    void removeHelp(AVLNode<Key, Value>* in_Node, int dif);
    void rotateRight(AVLNode<Key, Value>* node);
    void rotateLeft(AVLNode<Key, Value>* node);


};

/*
 * Recall: If key is already in the tree, you should 
 * overwrite the current value with the updated value.
 */
template<class Key, class Value>
void AVLTree<Key, Value>::insert (const std::pair<const Key, Value> &new_item)
{
    // TODO
    
    //EMPTY tree
    if( this -> root_ == nullptr){
      this -> root_ = new AVLNode<Key, Value>(new_item.first, new_item.second, nullptr);
      return;
    }

    //find where to insert
    AVLNode<Key, Value>* currNode = static_cast<AVLNode<Key, Value>*>(this -> root_);
    AVLNode<Key, Value>* parent = currNode;

    //check in case empty tree
    if(currNode == nullptr) return;
    if( parent == nullptr) return;

    //insert loc find
    while( currNode != nullptr){
      parent = currNode;

      //move right
      if(new_item.first > currNode -> getKey()){
        currNode = currNode -> getRight();
      }
      //move left
      else if( new_item.first < currNode -> getKey()){
        currNode = currNode -> getLeft();
      }
      else {
        //key found --> just update value
        currNode -> setValue(new_item.second);
        return;
      }
    }

    //new node
    AVLNode<Key, Value>* temp = new AVLNode<Key, Value>(new_item.first, new_item.second, parent);
    
    //add node to parent + update balance
    if( new_item.first < parent-> getKey()){
      parent -> setLeft(temp);
      parent -> updateBalance(-1);  //left --> dec balance
    }
    else{
      parent -> setRight(temp);
      parent -> updateBalance(1); //right --> inc balance
    }
    //REBALANCE
    if (parent -> getBalance() != 0){
      insertHelp(parent, temp);
    }

}

/*
 * Recall: The writeup specifies that if a node has 2 children you
 * should swap with the predecessor and then remove.
 */
template<class Key, class Value>
void AVLTree<Key, Value>:: remove(const Key& key)
{
    // TODO

  //find what to remove
  if(this -> internalFind(key) == nullptr) return;

  AVLNode<Key, Value>* currNode = static_cast<AVLNode<Key, Value>*>(this -> internalFind(key));
  if(currNode == nullptr) return;

  //p not null
  if( currNode != nullptr && currNode -> getLeft() != nullptr && currNode -> getRight() != nullptr){
    AVLNode<Key, Value>* prev = static_cast<AVLNode<Key, Value>*>(this -> predecessor(currNode));
    if(prev != nullptr){
      nodeSwap(prev, currNode);
    }
  }


  AVLNode<Key, Value>* parentNode = currNode -> getParent();
  AVLNode<Key, Value>* childNode = nullptr;

  if(currNode -> getLeft() != nullptr){
    childNode = static_cast<AVLNode<Key, Value>*>(currNode -> getLeft());
  }
  else{
    childNode = static_cast<AVLNode<Key, Value>*>(currNode -> getRight());
  }
  if( childNode != nullptr){
    childNode -> setParent(parentNode);
  }
  bool left = true;
  if (parentNode == nullptr) this -> root_ = childNode;
  else{
    if(currNode == parentNode -> getLeft()){
      parentNode -> setLeft(childNode);
    }
    else{
      parentNode -> setRight(childNode);
      left = false;
    }
  }

  delete currNode;
  if(left){
    removeHelp(parentNode, 1);
  }
  else removeHelp(parentNode, -1);

    

}

template<class Key, class Value>
void AVLTree<Key, Value>::removeHelp(AVLNode<Key, Value>* in_Node, int dif){
  
  //node null?
  if(in_Node == nullptr) return;

  //find parent
  AVLNode<Key, Value>* parentNode = in_Node -> getParent();
  int next_dif = 0;

  //node on left or right
  if(parentNode != nullptr){
    if(parentNode -> getLeft() == in_Node){
      next_dif = 1;
    }
    else next_dif = -1;
  }

  //1. balance is -2
  if(in_Node -> getBalance() + dif == -2){
    AVLNode<Key, Value>* childNode = in_Node -> getLeft();
    if(childNode != nullptr){
      //1.1 --> left is -1
      if(childNode -> getBalance() == -1){
        rotateRight(in_Node);
        in_Node -> setBalance(0);
        childNode -> setBalance(0);
        removeHelp(parentNode, next_dif);
      }
      //1.2 --> left is 0
      else if( childNode -> getBalance() == 0){
        rotateRight(in_Node);
        in_Node -> setBalance(-1);
        childNode -> setBalance(1);
        return;
      }
      //1.3 --> left is 1
      else if( childNode -> getBalance() == 1){
        //double rot
        AVLNode<Key, Value>* Gparent = childNode->getRight();
        rotateLeft(childNode);
        rotateRight(in_Node);

        if(Gparent -> getBalance() == 1){
          in_Node -> setBalance(0);
          childNode -> setBalance(-1);
          Gparent -> setBalance(0);
        }
        else if(Gparent -> getBalance() == 0){
          in_Node -> setBalance(0);
          childNode -> setBalance(0);
          Gparent -> setBalance(0);
        }
        else if( Gparent -> getBalance() == -1){
          in_Node -> setBalance(1);
          childNode -> setBalance(0);
          Gparent -> setBalance(0);
        }
        removeHelp(parentNode, next_dif);
        return;
      }
    }
  }
  //2. balance is 2
  else if(in_Node -> getBalance() + dif == 2){
    AVLNode<Key, Value>* childNode = in_Node -> getRight();
    if(childNode != nullptr){
      if(childNode -> getBalance() == 1){
        rotateLeft(in_Node);
        in_Node -> setBalance(0);
        childNode -> setBalance(0);
        removeHelp(parentNode, next_dif);
      }
      else if( childNode -> getBalance() == 0){
        rotateLeft(in_Node);
        in_Node -> setBalance(1);
        childNode -> setBalance(-1);
        return;
      }
      else if(childNode -> getBalance() == -1){
        AVLNode<Key, Value>* Gparent = childNode -> getLeft();
        rotateRight(childNode);
        rotateLeft(in_Node);
        if(Gparent -> getBalance() == -1){
          in_Node -> setBalance(0);
          childNode -> setBalance(1);
          Gparent-> setBalance(0);
        }
        else if(Gparent -> getBalance() == 0){
          in_Node -> setBalance(0);
          childNode -> setBalance(0);
          Gparent-> setBalance(0);
        }
        else if(Gparent -> getBalance() == 1){
          in_Node -> setBalance(-1);
          childNode -> setBalance(0);
          Gparent-> setBalance(0);
        }
        removeHelp(parentNode, next_dif);
        return;
      }
    }
  }
  //3. small imbalance
  else if(in_Node -> getBalance() + dif == -1){
    //more left
    in_Node -> setBalance(-1);
    return;
  }
  else if(in_Node -> getBalance() + dif == 1){
    //more right
    in_Node -> setBalance(1);
    return;
  }
  else if(in_Node -> getBalance() + dif == 0){
    //balance is 0
    in_Node -> setBalance(0);
    removeHelp(parentNode, next_dif);
    return;
  }


  
}

template<class Key, class Value>
void AVLTree<Key, Value>::insertHelp(AVLNode<Key, Value>* parent, AVLNode<Key, Value>* node){
  
  //parent and Gparent check
  if(parent == nullptr) return;
  if(parent -> getParent() == nullptr) return;

  AVLNode<Key, Value>* Gparent = parent -> getParent();
  if(Gparent == nullptr){
    return;
  }

  //left insert
  if(Gparent -> getLeft() == parent){
    Gparent -> updateBalance(-1);
    //1. balance at Gparent == 0
    if(Gparent -> getBalance() == 0){
      return;
    }
    //2. balance at Gparent == 1
    else if(Gparent -> getBalance() == -1){
      insertHelp(Gparent, parent);
    }
    //3. balance at Gparent == 2
    else if( Gparent -> getBalance() == -2){
      //rot
      if( parent -> getLeft() == node){
        //zig-zag rot right
        rotateRight(Gparent);
        parent -> setBalance(0);
        Gparent -> setBalance(0);
      }
      else{
        //zig-zag double rot
        rotateLeft(parent);
        rotateRight(Gparent);
        //A
        if(node -> getBalance() == -1){
          parent -> setBalance(0);
          Gparent -> setBalance(1);
          node -> setBalance(0);
        }
        //B
        else if(node -> getBalance() == 0){
          parent -> setBalance(0);
          Gparent -> setBalance(0);
          node -> setBalance(0);
        }
        //C
        else if(node -> getBalance() == 1){
          parent -> setBalance(-1);
          Gparent -> setBalance(0);
          node -> setBalance(0);
        }
      }
    }
  }
  else{
    //!!copy of above so could cause COPY ERROR!!
      Gparent -> updateBalance(1);
    //1. balance at Gparent == 0
    if(Gparent -> getBalance() == 0){
      return;
    }
    //2. balance at Gparent == 1
    else if(Gparent -> getBalance() == 1){
      insertHelp(Gparent, parent);
    }
    //3. balance at Gparent == 2
    else if( Gparent -> getBalance() == 2){
      //zig-zag so rot left
      if( parent -> getRight() == node){
        rotateLeft(Gparent);
        parent -> setBalance(0);
        Gparent -> setBalance(0);
      }
      else{
      //zig-zag double rot
        rotateRight(parent);
        rotateLeft(Gparent);
        //A
        if(node -> getBalance() == 1){
          parent -> setBalance(0);
          Gparent -> setBalance(-1);
          node -> setBalance(0);
        }
        //B
        else if(node -> getBalance() == 0){
          parent -> setBalance(0);
          Gparent -> setBalance(0);
          node -> setBalance(0);
        }
        //C
        else if(node -> getBalance() == -1){
          parent -> setBalance(1);
          Gparent -> setBalance(0);
          node -> setBalance(0);
        }
      }
    }
  }
}

template<class Key, class Value>
void AVLTree<Key, Value>::rotateLeft(AVLNode<Key, Value>* node){
  
  if(node == nullptr) return;

  AVLNode<Key, Value>* right = node -> getRight();

  if( right == nullptr) return;

  //move right sub to left
  node -> setRight( right -> getLeft());
  if( right -> getLeft() != nullptr) right -> getLeft() -> setParent(node);

  //make right child
  right -> setParent(node -> getParent());
  if( right -> getParent() == nullptr){
    //root rot
    this -> root_ = right;
  }
  else if( node == node -> getParent() -> getLeft()) node -> getParent() -> setLeft(right);
  else node -> getParent() -> setRight(right);

  //end rot
  right -> setLeft(node);
  node -> setParent(right);

}

template<class Key, class Value>
void AVLTree<Key, Value>::rotateRight(AVLNode<Key, Value>* node){
  if(node == nullptr) return;
  //right rot
  AVLNode<Key, Value>* left = node -> getLeft();
  if (left == nullptr) return;

  //move right sub to left
  node -> setLeft(left -> getRight());


  if( left -> getRight() != nullptr){
    left -> getRight() -> setParent(node);
  }

  left -> setParent(node -> getParent());
  if( left -> getParent() == nullptr){
    this -> root_ = left;
  }
  else if( node == node -> getParent() -> getLeft()){
    node -> getParent() -> setLeft(left);
  }
  else node -> getParent() -> setRight(left);
  left -> setRight(node);
  node -> setParent(left);

}


template<class Key, class Value>
void AVLTree<Key, Value>::nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2)
{
    BinarySearchTree<Key, Value>::nodeSwap(n1, n2);
    int8_t tempB = n1->getBalance();
    n1->setBalance(n2->getBalance());
    n2->setBalance(tempB);
}


#endif
