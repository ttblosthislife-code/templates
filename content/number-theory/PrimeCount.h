/**
 * Author: Bao Tran
 * Date: 2026-11-17
 * Source: OI wiki
 * Description: Counts number of primes up to $N$.
 * Time: $O(N^{3/4}/\log N)$, ~16ms for $N=10^{11}$.
 */
#pragma once

typedef vector<ll> vl;
ll primeCount(const ll N) {
	if (N <= 1) return 0;
	if (N == 2) return 1;
	const int sq = (int)sqrtl(N);
	int s = (1+sq)/2;
	vi small_ans(s); iota(all(small_ans),0);
	vi roughs(s); vl large_ans(s); 
	rep(i,0,s) {
		roughs[i] = 2*i+1;
		large_ans[i] = (N/roughs[i]-1)/2;
	}
	auto divide = [&](ll n, ll d) { return int((double)n/d); };
	auto half = [&](int n) { return (n-1)/2; };
	vector<bool> skip(sq+1);
	int pc = 0;
	for (int p = 3; p <= sq; p += 2) if (!skip[p]) {
		int q = p*p; if ((ll)q*q > N) break;
		skip[p] = 1; for (int i = q; i <= sq; i += 2*p) skip[i] = 1;
		int ns = 0;
		rep(k,0,s) {
			int i = roughs[k]; if (skip[i]) continue; 
			ll d = (ll)i*p;
			large_ans[ns] = large_ans[k]+pc;
			large_ans[ns] -= d <= sq ? large_ans[small_ans[d/2]-pc] : small_ans[half(divide(N,d))];
			roughs[ns++] = i;
		}
		s = ns;
		for (int i = half(sq), j = (sq/p-1)|1; j >= p; j -= 2) {
			int c = small_ans[j/2]-pc;
			for (int e = j*p/2; i >= e; --i) small_ans[i] -= c;
		}
		++pc;
	}
	rep(k,1,s) large_ans[0] -= large_ans[k];
	large_ans[0] += (ll)(s+2*(pc-1))*(s-1)/2;
	rep(l,1,s) {
		int q = roughs[l]; ll m = N/q;
		int e = small_ans[half(int(m/q))]-pc; if (e <= l) break;
		rep(k,l+1,e+1) large_ans[0] += small_ans[half(divide(m,roughs[k]))];
		large_ans[0] -= (ll)(e-l)*(pc+l-1);
	}
	return large_ans[0]+1;
}