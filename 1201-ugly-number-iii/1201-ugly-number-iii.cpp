class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        const long long LIMIT = 4000000000LL; // Safely above max possible answer (2e9)

        auto safeLcm = [&](long long x, long long y) -> long long {
            long long g = std::gcd(x, y);
            long long val = x / g;
            if (y > LIMIT / val) return LIMIT + 1;
            return val * y;
        };

        long long lcmAB = safeLcm(la, lb);
        long long lcmBC = safeLcm(lb, lc);
        long long lcmAC = safeLcm(la, lc);
        long long lcmABC = safeLcm(lcmAB, lc);

        auto countUgly = [&](long long x) -> long long {
            return (x / la) + (x / lb) + (x / lc)
                 - (x / lcmAB) - (x / lcmBC) - (x / lcmAC)
                 + (x / lcmABC);
        };

        long long low = 1, high = 2000000000LL;
        while (low < high) {
            long long mid = low + (high - low) / 2;
            if (countUgly(mid) >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return static_cast<int>(low);
    }
};