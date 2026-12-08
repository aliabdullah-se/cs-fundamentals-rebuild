#include <iostream>
#include <vector>
using namespace std;

int main() 
{

    ios::sync_with_stdio(false);
    cin.tie(NULL);

    vector<int> num;
    num.push_back(10);
    num.push_back(20);
    num.push_back(30);

   int n = num.size();

   cout<<n;
   cout<<endl;
    
    for(int n : num)
    {
        cout<< n << " , ";
    }
    
    system("pause");
    return 0;
}