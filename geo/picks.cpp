```// Vertices must be in order around the polygon (clockwise or counter-clockwise)
long double polygonArea(const vector<pair<int, int>>& p) {
    int n = p.size();
    if (n < 3) return 0;

    __int128 sum = 0;                       // avoids overflow while summing
    for (int i = 0; i < n; i++) {
        auto [x1, y1] = p[i];
        auto [x2, y2] = p[(i + 1) % n];     // wraps last vertex to first
        sum += (long long)x1 * y2 - (long long)x2 * y1;
    }
    long long twice = (long long)sum;       // signed, equals 2 * area
    return llabs(twice) / 2.0L;
}```
