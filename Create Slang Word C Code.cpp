#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#define ALPHABET_SIZE 26

struct TNode{
    struct TNode* child[ALPHABET_SIZE];
    char description[200]; // Mengganti ke character array
    bool endWord;
};

// Fungsi untuk membuat dan menginisialisasi sebuah simpul Trie baru
struct TNode* createNode(){
    struct TNode* newNode = (struct TNode*)malloc(sizeof(struct TNode));
    if(newNode){
        newNode->endWord = false;
        newNode->description[0] = '\0'; // Inisialisasi deskripsi kosong pada awalnya
        for(int i = 0; i < ALPHABET_SIZE; i++){
            newNode->child[i] = NULL; // Semua anak diatur ke NULL
        }
    }
    return newNode;
}

bool space(char str[]){
    int i;
    for(i = 0; str[i] != '\0'; i++){
        if (str[i] == ' '){
            return true;
        }
    }
    return false;
}

// Fungsi untuk menghitung total kata
bool countWords(char str[]){
    int count = 0;
    int word = 0;
    int i;
    for(i = 0; str[i] != '\0'; i++){
    	if (str[i] == ' '){
            word = 0;
        }
		else if (!word){
            word = 1;
            count++;
        }
    }
    return count > 2; // Jika lebih dari 2 maka akan return true
}

// Fungsi untuk mencari sebuah kata dalam trie
bool search(struct TNode* root, char key[200]){
    struct TNode* curr = root;
    for(int i = 0; key[i] != '\0'; i++){
        int index = key[i] - 'a'; // Menghitung indeks anak berdasarkan huruf
        if(!curr->child[index]){
            printf("Word does not exist\n"); 
            return false;
        }
        curr = curr->child[index]; // Memindahkan ke anak yang sesuai
    }
    if(curr && curr->endWord){
        printf("Found\nSlang word: %s\nDescription : %s\n", key, curr->description); // Kata ditemukan
        return true;
    } 
	else{
        printf("Word does not exist\n"); 
        return false;
    }
}

// Fungsi untuk memasukkan kata dan deskripsi ke dalam trie
void insert(struct TNode* root, char key[200], char description[200]){
    struct TNode* curr = root;
    for(int i = 0; key[i] != '\0'; i++){
        int index = key[i] - 'a'; // Menghitung indeks anak berdasarkan huruf
        if(!curr->child[index]){
			curr->child[index] = createNode(); // Membuat simpul baru jika belum ada
        }
        curr = curr->child[index]; // Memindahkan ke anak yang sesuai
    }
    curr->endWord = true; // Tandai akhir dari kata
    strcpy(curr->description, description); // Menyalin deskripsi kata ke dalam simpul
}

// Fungsi untuk mengubah deskripsi sebuah kata jika kata tersebut sudah ada di dalam trie
void updateDescription(struct TNode* root, char key[200], char newDescription[200]){
    struct TNode* curr = root;
    for(int i = 0; key[i] != '\0'; i++){
        int index = key[i] - 'a'; // Menghitung indeks anak berdasarkan huruf
        if(!curr->child[index]) {
            printf("Word does not exist\n"); 
            return;
        }
        curr = curr->child[index]; // Memindahkan ke anak yang sesuai
    }
    if(curr && curr->endWord){
        strcpy(curr->description, newDescription); // Perbarui deskripsi kata
        printf("Successfully updated a slang word: '%s' with description: %s\n", key, curr->description); // Deskripsi diperbarui
    } 
	else{
        printf("Word does not exist\n");
    }
}

// Fungsi untuk menambahkan kata baru atau memperbarui deskripsi jika kata sudah ada
void addWord(struct TNode* root){
    char key[200];
    char description[200];
    
    do{
		printf("Input a new slang word [Must be more than 1 characters and contains no space]: ");
    	scanf("%[^\n]", key); getchar();
	}
	while(strlen(key) < 2 || space(key));

	do{
		printf("Input a new slang word description [Must be more than 2 words]: ");
    	scanf("%[^\n]", description); getchar();
	}
	while(!countWords(description));

    
    struct TNode* curr = root;
    int length = strlen(key);
    for(int i = 0; i < length; i++){
        int index = key[i] - 'a'; // Menghitung indeks anak berdasarkan huruf
        if(!curr->child[index]){
            curr->child[index] = createNode(); // Membuat simpul baru jika belum ada
        }
        curr = curr->child[index]; // Memindahkan ke anak yang sesuai
    }
    
    if(curr->endWord){
        strcpy(curr->description, description); // Memperbarui deskripsi jika kata sudah ada
        printf("Successfully updated a slang word: '%s' with description: %s\n", key, curr->description); // Deskripsi diperbarui
    } 
	else{
        curr->endWord = true;
        strcpy(curr->description, description); // Menyalin deskripsi kata ke dalam simpul
        printf("Successfully released new slang word: '%s' with description: %s\n", key, curr->description); // Kata baru ditambahkan
    }
}

// Fungsi rekursif untuk mencari dan menampilkan semua kata yang dimulai dengan sebuah prefix
void findEndWord(struct TNode* root, char prefix[], int idx){
    if(root->endWord){
        prefix[idx] = '\0';
        printf("Word: %s with description: %s\n", prefix, root->description); // Menampilkan kata dan deskripsinya
    }
    for(int i = 0; i < ALPHABET_SIZE; i++){
        if(root->child[i]){
            prefix[idx] = i + 'a'; // Menambahkan huruf ke prefix
            findEndWord(root->child[i], prefix, idx + 1); // Melanjutkan pencarian ke anak berikutnya
        }
    }
}

// Fungsi untuk menemukan dan menampilkan semua kata yang dimulai dengan sebuah prefix
void findWord(struct TNode* root, char prefix[200]){
    struct TNode* curr = root;
    int n = strlen(prefix);
    char word[n + 1];
    for(int i = 0; i < n; i++){
        int index = prefix[i] - 'a'; // Menghitung indeks anak berdasarkan huruf
        if(!curr->child[index]){
            printf("There is no prefix '%s' in the dictionary\n", prefix); // Tidak ada kata yang ditemukan
            return;
        }
        word[i] = prefix[i]; // Menyalin prefiks ke array kata
        curr = curr->child[index]; // Memindahkan ke anak yang sesuai
    }
    word[n] = '\0'; 
    findEndWord(curr, word, n); // Memanggil fungsi rekursif untuk menampilkan kata-kata
}

// Fungsi rekursif untuk menampilkan semua kata dalam trie secara urut
void viewEnd(struct TNode* root, char word[], int level){
    if(root->endWord){
        word[level] = '\0'; // Menambahkan penghapusan string
        printf("Word: %s with description: %s\n", word, root->description); // Menampilkan kata dan deskripsinya
    }
    for(int i = 0; i < ALPHABET_SIZE; i++){
        if(root->child[i]){
            word[level] = i + 'a'; // Menambahkan huruf ke array kata
            viewEnd(root->child[i], word, level + 1); // Melanjutkan ke child berikutnya
        }
    }
}

// Fungsi untuk menampilkan semua kata dalam trie secara urut
void viewAll(struct TNode* root){
    char word[200];
    int flag = 1;
    for(int i = 0; i < ALPHABET_SIZE; i++){
    	if(root->child[i] != NULL){
    		flag = 0;
			break;	
		}
	}
	if(flag){
		printf("There is no slang word yet in the dictionary\n");
		return;
	}
    viewEnd(root, word, 0); // Memanggil fungsi rekursif untuk menampilkan kata-kata
}

// Fungsi untuk menampilkan menu dan mengarahkan ke fungsi yang sesuai berdasarkan pilihan pengguna
void showMenu(struct TNode* root){
    int choice;
    printf("1. Release a new slang word\n");
    printf("2. Search a slang word\n");
    printf("3. View all slang words starting with a certain prefix word\n");
    printf("4. View all slang words\n");
    printf("5. Exit\n");
    printf("Input your choice: ");
    scanf("%d", &choice); // Membaca pilihan yang dipilih
    getchar(); // Clear input buffer
    
    switch(choice){
        case 1:
            addWord(root); // Menambahkan kata
            break;
        case 2:
            {
            	char input[200];
				do{
					printf("Input a slang word to be searched [Must be more than 1 character and contains no space]: ");
                	scanf("%[^\n]", input); getchar();
				} 
				while(space(input) || strlen(input) < 2);
                search(root, input);
                break;
            }
        case 3:
            {
                char prefix[200];
                printf("Input a prefix to be searched: ");
                scanf("%s", prefix); 
                findWord(root, prefix); // Mencari dan menampilkan kata-kata yang dimulai dengan prefix
                break;
            }
        case 4:
            viewAll(root);
            break;
        case 5:
        	printf("Thankyou... Have a nice day :)");
            exit(0); // Keluar dari program
        default:
            printf("Invalid choice\n");
    }
}

// Fungsi utama program
int main(){
    struct TNode* root = createNode(); 
    
    // Custom Cases //
    insert(root, "hi", "loha hello hello"); 
    insert(root, "halo", "loha halo halo");
    insert(root, "persona", "The Earth One");
    insert(root, "personb", "The Earth Two");
    insert(root, "personc", "The Earth Three");
    insert(root, "persond", "The Earth Four");
    insert(root, "persone", "The Earth Five");
    insert(root, "personf", "The Earth Six");
    insert(root, "persong", "The Earth Seven");
    insert(root, "personh", "The Earth Eight");
    insert(root, "personi", "The Earth Nine");
    insert(root, "personj", "The Earth Ten");
    insert(root, "personk", "The Earth Eleven");
    insert(root, "personl", "The Earth Twelve");
    insert(root, "personm", "The Earth Thirteen");

    while(1){
        showMenu(root);
    }

    return 0;
}

