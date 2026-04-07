#include <stdio.h>
#include <stdlib.h>

typedef struct N{
    int val;
    struct N* left;
    struct N* right;
}node;
node* ekle(node* agac,int x){
    if(agac==NULL){
        node* root=(node*)malloc(sizeof(node));
        root->right=NULL;
        root->left=NULL;
        root->val=x;
        return root;
    }
    if(agac->val<x){
        agac->right=ekle(agac->right,x);
        return agac;
    }else{
        agac->left=ekle(agac->left,x);
        return agac;
    }
}
void dolas(node* agac){
    if(agac==NULL){
        return ;
    }
    dolas(agac->left);
    printf("%d ",agac->val);
    dolas(agac->right);
}
int bul(node* agac,int aranan){
    if(agac==NULL){
        return -1;
    }
    if(agac->val==aranan){
        return 1;
    }
    if(aranan<agac->val){
        return bul(agac->left,aranan);
    }else{
        return bul(agac->right,aranan);
    }
}
int max(node* agac){
    while(agac->right!=NULL){
        agac=agac->right;
    }
    return agac->val;
}
int min(node* agac){
    while(agac->left!=NULL){
        agac=agac->left;
    }
    return agac->val;
}
node* sil(node* agac, int aranan) {
    if (agac == NULL) return NULL;

    if (agac->val == aranan) {

        if (agac->left == NULL && agac->right == NULL) {
            free(agac); 
            return NULL; 
        }

        if (agac->left == NULL) {
            node* temp = agac->right;
            free(agac);
            return temp;
        }
        if (agac->right == NULL) {
            node* temp = agac->left;
            free(agac);
            return temp;
        }

        agac->val = min(agac->right);
        agac->right = sil(agac->right, agac->val);
        return agac;
    }

    if (agac->val < aranan) {
        agac->right = sil(agac->right, aranan); 
    } else {
        agac->left = sil(agac->left, aranan);  
    }
    return agac; 
}
int getHeight(node* agac){
    if(agac==NULL){
        return -1;
    }
    int left=getHeight(agac->left);
    int right=getHeight(agac->right);
    if(left>right){
        return left+1;
    }else{
        return right+1;
    }
}





int main() {
    node* root = NULL;

    // 1. Veri Ekleme (ekle fonksiyonu testi)
    // Karışık ekleyelim ki ağaç düzgün oluşsun
    root = ekle(root, 50);
    root = ekle(root, 30);
    root = ekle(root, 70);
    root = ekle(root, 20);
    root = ekle(root, 40);
    root = ekle(root, 60);
    root = ekle(root, 80);

    // 2. Ağacı Dolaşma (In-order: Küçükten büyüğe sıralı vermeli)
    printf("Agac icindeki sayilar (In-order): ");
    dolas(root);
    printf("\n");

    // 3. Max ve Min Bulma
    printf("En buyuk deger: %d\n", max(root));
    printf("En kucuk deger: %d\n", min(root));

    // 4. Arama Yapma (bul fonksiyonu testi)
    int aranan = 40;
    if (bul(root, aranan) == 1) {
        printf("%d degeri agacta bulundu.\n", aranan);
    } else {
        printf("%d degeri agacta yok.\n", aranan);
    }

    aranan = 100;
    if (bul(root, aranan) == 1) {
        printf("%d degeri agacta bulundu.\n", aranan);
    } else {
        printf("%d degeri agacta yok.\n", aranan);
    }

    return 0;
}