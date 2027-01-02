class Solution {
public:
    int secondHighest(string s) {
        int maxi=-1;
        int second=-1;
        for(int i=0;i<s.length();i++){
            if(isdigit(s[i])){
                int val=s[i]-'0';
                if(val>maxi){
                    second=maxi;
                    maxi=val;
                }else if(val<maxi && val>second){
                    second=val;
                }
            }
        }
        return second;
    }
};