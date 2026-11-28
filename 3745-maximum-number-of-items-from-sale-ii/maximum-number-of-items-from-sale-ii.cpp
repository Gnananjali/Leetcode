
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int maxFactor = 0;
        int minPrice = INT_MAX;

        for (auto& item : items) {
            maxFactor = max(maxFactor, item[0]);
            minPrice = min(minPrice, item[1]);
        }

        vector<int> freq(maxFactor + 1, 0);

        for (auto& item : items) {
            freq[item[0]]++;
        }

        vector<int> total(maxFactor + 1, 0);

        for (int f = 1; f <= maxFactor; f++) {
            for (int multiple = f; multiple <= maxFactor; multiple += f) {
                total[f] += freq[multiple];
            }
        }

        vector<pair<int, int>> batches;

        for (auto& item : items) {
            int factor = item[0];
            int price = item[1];
            int gain = total[factor] - 1;

            if (gain > 0 && price < 2 * minPrice) {
                batches.push_back({price, gain});
            }
        }

        sort(batches.begin(), batches.end());

        long long remaining = budget;
        long long ans = 0;

        for (auto& [price, gain] : batches) {
            long long take = min((long long)gain, remaining / price);

            ans += take * 2;
            remaining -= take * price;
        }

        ans += remaining / minPrice;

        return (int)ans;
    }
};
