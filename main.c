
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure of a Directory Node
struct Node
{
    char name[50];
    struct Node *left;
    struct Node *right;
};

// Function to create a new directory
struct Node* createNode(char name[])
{
    struct Node *newNode;

    newNode = (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    strcpy(newNode->name, name);
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Function to search a directory
struct Node* searchDirectory(struct Node *root, char name[])
{
    if (root == NULL)
        return NULL;

    if (strcmp(root->name, name) == 0)
        return root;

    struct Node *found;

    found = searchDirectory(root->left, name);

    if (found != NULL)
        return found;

    return searchDirectory(root->right, name);
}

// Function to check duplicate directory names
int isDuplicate(struct Node *root, char name[])
{
    return searchDirectory(root, name) != NULL;
}

// Function to add a new directory
void addDirectory(struct Node *root)
{
    char parentName[50];
    char newName[50];
    char position;

    if (root == NULL)
    {
        printf("Create root directory first!\n");
        return;
    }

    printf("Enter parent directory name: ");
    fgets(parentName, sizeof(parentName), stdin);
    parentName[strcspn(parentName, "\n")] = '\0';

    struct Node *parent = searchDirectory(root, parentName);

    if (parent == NULL)
    {
        printf("Parent directory not found!\n");
        return;
    }

    printf("Enter new directory name: ");
    fgets(newName, sizeof(newName), stdin);
    newName[strcspn(newName, "\n")] = '\0';

    if (strlen(newName) == 0)
    {
        printf("Directory name cannot be empty!\n");
        return;
    }

    if (isDuplicate(root, newName))
    {
        printf("Directory already exists!\n");
        return;
    }

    printf("Enter position (L for Left / R for Right): ");
    scanf(" %c", &position);
    getchar();

    if (position == 'L' || position == 'l')
    {
        if (parent->left != NULL)
        {
            printf("Left directory already exists!\n");
            return;
        }

        parent->left = createNode(newName);
    }
    else if (position == 'R' || position == 'r')
    {
        if (parent->right != NULL)
        {
            printf("Right directory already exists!\n");
            return;
        }

        parent->right = createNode(newName);
    }
    else
    {
        printf("Invalid position!\n");
        return;
    }

    printf("Directory added successfully!\n");
}

// Preorder Traversal
void preorder(struct Node *root)
{
    if (root == NULL)
        return;

    printf("%s -> ", root->name);

    preorder(root->left);
    preorder(root->right);
}

// Inorder Traversal
void inorder(struct Node *root)
{
    if (root == NULL)
        return;

    inorder(root->left);

    printf("%s -> ", root->name);

    inorder(root->right);
}

// Postorder Traversal
void postorder(struct Node *root)
{
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);

    printf("%s -> ", root->name);
}

// Function to display directory hierarchy
void displayHierarchy(struct Node *root, int level)
{
    if (root == NULL)
        return;

    for (int i = 0; i < level; i++)
        printf("    ");

    printf("|-- %s\n", root->name);

    displayHierarchy(root->left, level + 1);
    displayHierarchy(root->right, level + 1);
}

// Function to count total directories
int countDirectories(struct Node *root)
{
    if (root == NULL)
        return 0;

    return 1 + countDirectories(root->left)
             + countDirectories(root->right);
}

// Function to free allocated memory
void freeTree(struct Node *root)
{
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);

    free(root);
}

// Main Function
int main()
{
    struct Node *root = NULL;

    int choice;
    char name[50];

    do
    {
        printf("\n====================================\n");
        printf("   FILE DIRECTORY HIERARCHY SIMULATOR\n");
        printf("====================================\n");

        printf("1. Create Root Directory\n");
        printf("2. Add New Directory\n");
        printf("3. Search Directory\n");
        printf("4. Display Directory Structure\n");
        printf("5. Preorder Traversal\n");
        printf("6. Inorder Traversal\n");
        printf("7. Postorder Traversal\n");
        printf("8. Count Total Directories\n");
        printf("9. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
            case 1:
                if (root != NULL)
                {
                    printf("Root directory already exists!\n");
                }
                else
                {
                    printf("Enter root directory name: ");
                    fgets(name, sizeof(name), stdin);
                    name[strcspn(name, "\n")] = '\0';

                    if (strlen(name) == 0)
                    {
                        printf("Name cannot be empty!\n");
                    }
                    else
                    {
                        root = createNode(name);
                        if (root != NULL)
                            printf("Root directory created successfully!\n");
                    }
                }
                break;

            case 2:
                addDirectory(root);
                break;

            case 3:
                printf("Enter directory name to search: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';

                if (searchDirectory(root, name) != NULL)
                    printf("Directory found successfully!\n");
                else
                    printf("Directory not found!\n");

                break;

            case 4:
                if (root == NULL)
                    printf("No directory structure available!\n");
                else
                {
                    printf("\nDirectory Hierarchy:\n");
                    displayHierarchy(root, 0);
                }
                break;

            case 5:
                printf("Preorder Traversal:\n");
                preorder(root);
                printf("NULL\n");
                break;

            case 6:
                printf("Inorder Traversal:\n");
                inorder(root);
                printf("NULL\n");
                break;

            case 7:
                printf("Postorder Traversal:\n");
                postorder(root);
                printf("NULL\n");
                break;

            case 8:
                printf("Total Directories: %d\n",
                       countDirectories(root));
                break;

            case 9:
                printf("Exiting Project...\n");
                freeTree(root);
                root = NULL;
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 9);

    return 0;
}
