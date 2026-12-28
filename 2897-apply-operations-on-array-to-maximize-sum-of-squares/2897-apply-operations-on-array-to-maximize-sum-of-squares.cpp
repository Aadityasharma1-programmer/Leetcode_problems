class Solution {
public:
    int maxSum(vector<int>& nums, int k) {
        long long mod = 1e9 + 7;

        vector<int> cnt(32, 0);

        for(int x : nums) {
            for(int i = 0; i < 32; i++) {
                if(x & (1LL << i)) {
                    cnt[i]++;
                }
            }
        }

        long long ans = 0;

        for(int i = 0; i < k; i++) {
            long long num = 0;

            for(int j = 0; j < 32; j++) {
                if(cnt[j] > 0) {
                    num |= (1LL << j);
                    cnt[j]--;
                }
            }

            ans = (ans + num * num) % mod;
        }

        return ans;
    }
};