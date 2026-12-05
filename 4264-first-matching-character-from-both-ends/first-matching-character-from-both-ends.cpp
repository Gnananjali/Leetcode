class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = s.size();
        int left=0, right=n-1;
        while(left<=right){
            if(s[left]!=s[right]){
                left++, right--;
            }else{
                return left;
            }

        }
        return -1;
    }
};