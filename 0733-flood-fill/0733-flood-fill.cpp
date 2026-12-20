class Solution {
private:
    void dfs(int sr, int sc, vector<vector<int>>& image,
             vector<vector<int>>& ans, int color, int iniColor,int delrow[],int delcol[]) {
        
        ans[sr][sc] = color;
        int n = image.size();
        int m = image[0].size();
        for (int i = 0; i < 4; i++) {
            int newrow = delrow[i] + sr;
            int newcol = delcol[i] + sc;
            if (newrow >= 0 && newrow < n && newcol >= 0 && newcol < m &&
                ans[newrow][newcol] == iniColor) {
                dfs(newrow, newcol, image, ans, color, iniColor,delrow,delcol);
            }
        }
    }
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc,
                                  int color) {
        int iniColor = image[sr][sc];
        if(iniColor == color){
            return image;
        }
        vector < vector<int>> ans = image;
        int delrow[] = {-1, 0, +1, 0};
        int delcol[] = {0, +1, 0, -1};
        dfs(sr, sc, image, ans, color, iniColor,delrow,delcol);
        return ans;
    }
};