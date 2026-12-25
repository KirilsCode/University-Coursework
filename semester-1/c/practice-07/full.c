#include <stdio.h>

int N;
void Input_N () {
    printf("Введите N =");
    scanf("%d",&N);
}
void Input(int arr[N]) {
    puts("Enter arr: ");
    for (int i = 0; i < N; i++) {
        scanf("%d", &arr[i]);
        }
    }

void Min_Max (int arr[N]) {
    for(int i = 0; i < N; i++){
        int min = arr[i];
        int minind = 0;
        for(int x = i; x < N ; x++){
            if(min >= arr[x]){
                min = arr[x];
                minind = x;
            }
        }
        int c = arr[i];
        arr[i] = arr[minind];
        arr[minind] = c;
    }
}

int minXmax (int arr[N]) {
int C = 1 ;

    for(int i = 1; i < N - 1; i++) {
        C = C * arr[i];
}
    return C;
}



void Output(int arr[N] , int S) {
    for (int i = 0; i < N; i++) {
        printf("%d ", arr[i]);
        }
    printf("\n");
    printf("Proizv: %d \n" , S  );
}

int main() {

    Input_N (N);
    int arr[N];
    Input(arr);
    Min_Max (arr);
    int S = minXmax (arr);
    Output(arr , S);

    return 0;
}


