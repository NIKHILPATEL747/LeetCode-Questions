class Solution {
private:
    long long lcm(long long x, long long y) {
        return (x / std::gcd(x, y)) * y;
    }

    long long countUgly(long long x, long long a, long long b, long long c,
                        long long ab, long long bc, long long ac, long long abc) {
        return (x / a) + (x / b) + (x / c)
             - (x / ab) - (x / bc) - (x / ac)
             + (x / abc);
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long ab = lcm(la, lb);
        long long bc = lcm(lb, lc);
        long long ac = lcm(la, lc);
        long long abc = lcm(ab, lc);

        long long low = 1;
        long long high = 2000000000LL;
        long long ans = high;

        while (low <= high) {
            long long mid = low + (high - low) / 2;
            if (countUgly(mid, la, lb, lc, ab, bc, ac, abc) >= n) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return static_cast<int>(ans);
    }
};