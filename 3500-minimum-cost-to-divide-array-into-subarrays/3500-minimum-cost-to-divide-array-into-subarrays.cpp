class Solution {
public:

    typedef long long ll;
    int n;
    ll memo[1001];
    ll solve(int l,int k,vector<ll>& prefixNum,vector<ll>& prefixCost){
        if(l==n) return 0;
        if(memo[l]!=-1) return memo[l];
        ll best=LLONG_MAX;
        ll upto_l_cost=(l>0) ? prefixCost[l-1] : 0;
        ll remaining_cost=prefixCost[n-1]-upto_l_cost; //l--n-1 coat
        for(int r=l;r<n;r++){
            ll l_to_r_cost=prefixCost[r]-upto_l_cost;
            ll total=(prefixNum[r]*l_to_r_cost)+(k*remaining_cost);
            best=min(best,total+solve(r+1,k,prefixNum,prefixCost));
        }
        return memo[l]=best;
    }
    ll minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        n=nums.size();
        vector<ll>prefixNum(n);
        vector<ll>prefixCost(n);
        prefixNum[0]=nums[0];
        prefixCost[0]=cost[0];
        for(int i=1;i<n;i++){
            prefixNum[i]=prefixNum[i-1]+nums[i];
            prefixCost[i]=prefixCost[i-1]+cost[i];
        }
        memset(memo,-1,sizeof(memo));
        return solve(0,k,prefixNum,prefixCost);
    }
};