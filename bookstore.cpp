#include<iostream>
using namespace std;

struct node
{
    int id;
    string title, author, pub;
    int pages;
    node *left, *right;
};

node *root = NULL;

// 🔹 Insert
void insert()
{
    node *n = new node;
    cout<<"Enter id title author pub pages:\n";
    cin>>n->id>>n->title>>n->author>>n->pub>>n->pages;
    n->left = n->right = NULL;

    if(root == NULL)
    {
        root = n;
        return;
    }

    node *t = root;
    while(1)
    {
        if(n->author < t->author)
        {
            if(t->left == NULL)
            {
                t->left = n;
                break;
            }
            t = t->left;
        }
        else
        {
            if(t->right == NULL)
            {
                t->right = n;
                break;
            }
            t = t->right;
        }
    }
}

// 🔹 Display
void display(node *t)
{
    if(t)
    {
        display(t->left);
        cout<<t->id<<" "<<t->author<<"\n";
        display(t->right);
    }
}

// 🔹 Search
void search()
{
    string a;
    cout<<"Enter author:";
    cin>>a;

    node *t = root;
    while(t)
    {
        if(a == t->author)
        {
            cout<<"Found: "<<t->id<<" "<<t->author<<"\n";
            return;
        }
        else if(a < t->author)
            t = t->left;
        else
            t = t->right;
    }
    cout<<"Not Found\n";
}

// 🔹 Delete (Iterative, simple)
void deleteNode()
{
    string a;
    cout<<"Enter author to delete:";
    cin>>a;

    node *parent = NULL, *curr = root;

    while(curr && curr->author != a)
    {
        parent = curr;
        if(a < curr->author)
            curr = curr->left;
        else
            curr = curr->right;
    }

    if(curr == NULL)
    {
        cout<<"Not Found\n";
        return;
    }

    // Case 1: Leaf
    if(curr->left == NULL && curr->right == NULL)
    {
        if(curr == root) root = NULL;
        else if(parent->left == curr) parent->left = NULL;
        else parent->right = NULL;
        delete curr;
    }

    // Case 2: One child
    else if(curr->left == NULL || curr->right == NULL)
    {
        node *child = (curr->left) ? curr->left : curr->right;

        if(curr == root) root = child;
        else if(parent->left == curr) parent->left = child;
        else parent->right = child;

        delete curr;
    }

    // Case 3: Two children
    else
    {
        node *sp = curr, *s = curr->right;

        while(s->left)
        {
            sp = s;
            s = s->left;
        }

        curr->author = s->author;
        curr->id = s->id;

        if(sp->left == s) sp->left = s->right;
        else sp->right = s->right;

        delete s;
    }

    cout<<"Deleted\n";
}

// 🔹 Main
int main()
{
    int ch;
    do{
        cout<<"\n1.Insert 2.Display 3.Search 4.Delete 0.Exit\n";
        cin>>ch;

        switch(ch)
        {
            case 1: insert(); break;
            case 2: display(root); break;
            case 3: search(); break;
            case 4: deleteNode(); break;
        }
    }while(ch!=0);
}