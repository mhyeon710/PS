#include <iostream>
#include <algorithm>
using namespace std;

int arr[1000];
int main() {
    int N; cin >> N;
    
    int mini = 10000;
    int suma = 0;
    for (int i=0; i<N; i++) {
        cin >> arr[i];
        suma += arr[i];
        
        if (arr[i] % 2) {
            mini = min(mini, arr[i]);
        }
    }
    
    if (suma % 2) suma -= mini;
    cout << suma;
    return 0;
}