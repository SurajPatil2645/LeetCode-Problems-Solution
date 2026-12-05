class Solution {
public:
    string resultingString(string s) {
        string ans;
        ans.reserve(s.size());

        for (char c : s) {
            if (!ans.empty()) {
                char prev = ans.back();
                int diff = abs(prev - c);
                if (diff == 1 || diff == 25) {
                    ans.pop_back();
                    continue;
                }
            }
            ans.push_back(c);
        }

        return ans;
    }
};