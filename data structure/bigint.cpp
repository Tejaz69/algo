// Arbitrary-precision signed integer (C++17)
// Storage: sign + magnitude, base 1e9, least significant limb first.
// Zero is an empty limb vector with neg_ == false.

class BigInt {
public:
    BigInt() = default;

    BigInt(long long v) : neg_(v < 0) {
        // Unsigned negation also handles LLONG_MIN safely
        unsigned long long u = static_cast<unsigned long long>(v);
        if (neg_) u = 0ULL - u;
        for (; u; u /= BASE) d_.push_back(u % BASE);
    }

    explicit BigInt(const std::string& s) {
        std::size_t start = (!s.empty() && (s[0] == '-' || s[0] == '+')) ? 1 : 0;
        if (start == s.size() ||
            s.find_first_not_of("0123456789", start) != std::string::npos)
            throw std::invalid_argument("invalid integer: " + s);

        // Read 9 digits at a time, from the right
        for (std::size_t end = s.size(); end > start;) {
            std::size_t begin = end - start > WIDTH ? end - WIDTH : start;
            d_.push_back(std::stoul(s.substr(begin, end - begin)));
            end = begin;
        }
        neg_ = s[0] == '-';
        trim();
    }

    std::string toString() const {
        if (d_.empty()) return "0";
        std::string s = neg_ ? "-" : "";
        s += std::to_string(d_.back());
        for (std::size_t i = d_.size() - 1; i-- > 0;) {
            std::string part = std::to_string(d_[i]);
            s += std::string(WIDTH - part.size(), '0') + part;  // keep inner zeros
        }
        return s;
    }

    // ---------- Arithmetic ----------
    BigInt operator-() const {
        BigInt r = *this;
        if (!r.d_.empty()) r.neg_ = !r.neg_;
        return r;
    }

    BigInt& operator+=(const BigInt& b) {
        if (neg_ == b.neg_) {
            d_ = addAbs(d_, b.d_);
        } else if (compareAbs(d_, b.d_) >= 0) {
            d_ = subAbs(d_, b.d_);
        } else {
            d_ = subAbs(b.d_, d_);
            neg_ = b.neg_;
        }
        trim();
        return *this;
    }

    BigInt& operator-=(const BigInt& b) { return *this += -b; }

    BigInt& operator*=(const BigInt& b) {
        Limbs r(d_.size() + b.d_.size(), 0);
        for (std::size_t i = 0; i < d_.size(); ++i) {
            std::uint64_t carry = 0;
            for (std::size_t j = 0; j < b.d_.size() || carry; ++j) {
                std::uint64_t cur = r[i + j] + carry;
                if (j < b.d_.size()) cur += std::uint64_t(d_[i]) * b.d_[j];
                r[i + j] = cur % BASE;
                carry = cur / BASE;
            }
        }
        neg_ = neg_ != b.neg_;
        d_ = std::move(r);
        trim();
        return *this;
    }

    // Returns {quotient, remainder}. Truncates toward zero, like built-in ints.
    static std::pair<BigInt, BigInt> divmod(const BigInt& a, const BigInt& b) {
        if (b.d_.empty()) throw std::domain_error("division by zero");
        BigInt q, r;
        q.d_.assign(a.d_.size(), 0);

        // Long division: each quotient limb is found by binary search
        for (std::size_t i = a.d_.size(); i-- > 0;) {
            r.d_.insert(r.d_.begin(), a.d_[i]);  // r = r * BASE + next limb
            r.trim();
            std::uint32_t lo = 0, hi = BASE - 1;
            while (lo < hi) {
                std::uint32_t mid = lo + (hi - lo + 1) / 2;
                if (compareAbs(mulSmall(b.d_, mid), r.d_) <= 0) lo = mid;
                else hi = mid - 1;
            }
            r.d_ = subAbs(r.d_, mulSmall(b.d_, lo));
            q.d_[i] = lo;
        }

        q.neg_ = a.neg_ != b.neg_;
        r.neg_ = a.neg_;
        q.trim();
        r.trim();
        return {q, r};
    }

    BigInt& operator/=(const BigInt& b) { return *this = divmod(*this, b).first; }
    BigInt& operator%=(const BigInt& b) { return *this = divmod(*this, b).second; }

    friend BigInt operator+(BigInt a, const BigInt& b) { return a += b; }
    friend BigInt operator-(BigInt a, const BigInt& b) { return a -= b; }
    friend BigInt operator*(BigInt a, const BigInt& b) { return a *= b; }
    friend BigInt operator/(BigInt a, const BigInt& b) { return a /= b; }
    friend BigInt operator%(BigInt a, const BigInt& b) { return a %= b; }

    // ---------- Comparison ----------
    friend bool operator==(const BigInt& a, const BigInt& b) {
        return a.neg_ == b.neg_ && a.d_ == b.d_;
    }
    friend bool operator<(const BigInt& a, const BigInt& b) {
        if (a.neg_ != b.neg_) return a.neg_;
        int c = compareAbs(a.d_, b.d_);
        return a.neg_ ? c > 0 : c < 0;
    }
    friend bool operator!=(const BigInt& a, const BigInt& b) { return !(a == b); }
    friend bool operator>(const BigInt& a, const BigInt& b) { return b < a; }
    friend bool operator<=(const BigInt& a, const BigInt& b) { return !(b < a); }
    friend bool operator>=(const BigInt& a, const BigInt& b) { return !(a < b); }

    // ---------- I/O ----------
    friend std::ostream& operator<<(std::ostream& os, const BigInt& x) {
        return os << x.toString();
    }
    friend std::istream& operator>>(std::istream& is, BigInt& x) {
        std::string s;
        if (is >> s) x = BigInt(s);
        return is;
    }

private:
    using Limbs = std::vector<std::uint32_t>;
    static constexpr std::uint32_t BASE = 1000000000;
    static constexpr std::size_t WIDTH = 9;

    Limbs d_;
    bool neg_ = false;

    static void strip(Limbs& v) {
        while (!v.empty() && v.back() == 0) v.pop_back();
    }

    void trim() {
        strip(d_);
        if (d_.empty()) neg_ = false;  // no "-0"
    }

    static int compareAbs(const Limbs& a, const Limbs& b) {
        if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
        for (std::size_t i = a.size(); i-- > 0;)
            if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
        return 0;
    }

    static Limbs addAbs(Limbs a, const Limbs& b) {
        std::uint32_t carry = 0;
        for (std::size_t i = 0; i < std::max(a.size(), b.size()) || carry; ++i) {
            if (i == a.size()) a.push_back(0);
            std::uint32_t cur = a[i] + carry + (i < b.size() ? b[i] : 0);
            carry = cur >= BASE;
            a[i] = carry ? cur - BASE : cur;
        }
        return a;
    }

    // Requires |a| >= |b|
    static Limbs subAbs(Limbs a, const Limbs& b) {
        std::uint32_t borrow = 0;
        for (std::size_t i = 0; i < a.size(); ++i) {
            std::int64_t cur = std::int64_t(a[i]) - borrow - (i < b.size() ? b[i] : 0);
            borrow = cur < 0;
            a[i] = cur < 0 ? cur + BASE : cur;
        }
        strip(a);
        return a;
    }

    static Limbs mulSmall(const Limbs& a, std::uint32_t m) {
        Limbs r;
        r.reserve(a.size() + 1);
        std::uint64_t carry = 0;
        for (std::uint32_t limb : a) {
            std::uint64_t cur = std::uint64_t(limb) * m + carry;
            r.push_back(cur % BASE);
            carry = cur / BASE;
        }
        if (carry) r.push_back(carry);
        strip(r);
        return r;
    }
};
