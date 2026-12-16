#include<iostream>
#include<fstream>
#include<string>
#include<vector>

using namespace std;

int main(void){
    int rule;
    if(!(cin>>rule)){
        return 1;
    }

    int rule_table[8];
    int temp=rule;
    for(int k=0;k<8;k++){
        rule_table[k]=temp%2;
        temp=temp/2;
    }

    const int num_cells=401;
    const int max_steps=200;

    vector<int> current(num_cells,0);
    current[200]=1;

    string filename="rule"+to_string(rule)+".txt";
    ofstream ofs(filename);
    if(!ofs){
        cout<<"ファイルを開けませんでした"<<filename<<endl;
        return 1;
    }

    for(int i=0;i<=max_steps;i++){
        for(int j=0;j<num_cells;j++){
            if(current[i]==1){
                ofs << '#';
            }else{
                ofs << ' ';
            }
        }
        ofs << endl;

        if(i==max_steps){
            break;
        }

        vector<int> next(num_cells,0);
        for(int i=0;i<num_cells;i++){
            int left;
            if(i>0){
                left=current[i-1];
            }else{
                left=0;
            }

            int center=current[i];

            int right;
            if(i+1<num_cells){
                right=current[i+1];
            }else{
                right=0;
            }

            int pattern=left*4+center*2+right;
            next[i]=rule_table[pattern];
        }
        current=next;
    }
    return 0;
}
