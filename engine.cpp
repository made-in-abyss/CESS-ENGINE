#include <bits/stdc++.h>
using namespace std;
///THIS IS A CHESS ENGINE DUBBED AS CESS/ENGINE
///MADE BY FIRLANCE, AKA github.com/made-in-abyss/
///I CLAIM FULL CREDIT
///PLS DO NOT DISTRIBUTE

//1 = king
//2 = queen
//3 = rook
//4 = bishop
//5 = horse
//6 = pawn
vector<pair<int, int>> directional[7] = {
    {},
    {{-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1}}, // 1: king
    {{-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1}}, // 2: queen
    {{-1,0},{1,0},{0,-1},{0,1}},                             // 3: rook
    {{-1,-1},{-1,1},{1,-1},{1,1}},                           // 4: bishop
    {{-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}}, // 5: horse
    {}  // 6: pawn
};
vector<vector<float>>weight = {
    {},
    {0.0f,  0.0f, 0.0f, 0.1f, 0.1f, 0.1f, 0.1f, 0.0f, 0.0f},
    {0.0f,  0.0f, 0.1f, 0.2f, 0.2f, 0.2f, 0.2f, 0.1f, 0.0f},
    {0.0f,  0.1f, 0.2f, 0.3f, 0.4f, 0.4f, 0.3f, 0.2f, 0.1f},
    {0.0f,  0.1f, 0.2f, 0.4f, 0.5f, 0.5f, 0.4f, 0.2f, 0.1f},
    {0.0f,  0.1f, 0.2f, 0.4f, 0.5f, 0.5f, 0.4f, 0.2f, 0.1f},
    {0.0f,  0.1f, 0.2f, 0.3f, 0.4f, 0.4f, 0.3f, 0.2f, 0.1f},
    {0.0f,  0.0f, 0.1f, 0.2f, 0.2f, 0.2f, 0.2f, 0.1f, 0.0f},
    {0.0f,  0.0f, 0.0f, 0.1f, 0.1f, 0.1f, 0.1f, 0.0f, 0.0f}
};
vector<float>type_val = {0.0f,200.0f, 70.0f,50.0f,30.f,30.0f,10.f};
bool is_slide[7] = {false,  false,  true,   true,  true,    false,  false};
struct valid_move{
    int i,j;
    int u,v;
    void output(){
        cout<<i<<" "<<j<<"->"<<u<<" "<<v<<"\n";
    }
};
class board{
private:
public:
    vector<int>s[9];
    int turn = 1;
    vector<int>& operator[](int i) {return s[i];}
    const vector<int>& operator[](int i) const {return s[i];}
    board(){
        for (int i = 1;i<=8;i++) s[i].assign(9,0);
        for (int i = 1;i<=8;i++){
            s[2][i] = 6;
            s[7][i] = -6;
        }
        s[1][1] = 3; s[8][1] = -3;
        s[1][2] = 5; s[8][2] = -5;
        s[1][3] = 4; s[8][3] = -4;
        s[1][4] = 2; s[8][4] = -2;
        s[1][5] = 1; s[8][5] = -1;
        s[1][6] = 4; s[8][6] = -4;
        s[1][7] = 5; s[8][7] = -5;
        s[1][8] = 3; s[8][8] = -3;
    }
    board replicate(){
        board other;
        other.turn = turn;
        for (int i = 1;i<=8;i++){
            for(int j = 1;j<=8;j++)other[i][j] = s[i][j];
        }
        return other;
    }

    board assume_move(valid_move make){
        board future = replicate();
        int v = future[make.i][make.j];
        future[make.u][make.v] = v;
        future[make.i][make.j] = 0;
        future.turn*=-1;
        return future;
    }

    float rating(){
        float black_rating = 0.0f;
        float white_rating = 0.0f;
        for (int i =1;i<=8;i++){
            for(int j = 1;j<=8;j++){
                int type = abs(s[i][j]);
                if (s[i][j]>0){
                    if (type == 1)white_rating+=type_val[type]*(1.0f-weight[i][j]);
                    else white_rating+=type_val[type]*(1.0f+weight[i][j]);
                }
                else if (s[i][j]<0){
                    if (type == 1)black_rating+=type_val[type]*(1.0f-weight[i][j]);
                    else black_rating+=type_val[type]*(1.0f+weight[i][j]);
                }
            }
        }
        float sum = black_rating+white_rating;
        black_rating = black_rating/sum;
        white_rating = white_rating/sum;
        return white_rating-black_rating;
    }


    bool is_check(int side){
        for(int i = 1;i<=8;i++){
            for(int j =1;j<=8;j++){
                if (s[i][j]*side<=0) continue;
                int type = abs(s[i][j]);
                if (type == 1){
                    return ((get_all_attacking_squares(side*-1))[i][j]==true);
                }
            }
        }
        return false;
    }

    bool in_bounds(int i,int j){
        return (i>=1 and i<=8 and j>=1 and j<=8);
    }

    bool test_move(valid_move pass,int side){
        if (in_bounds(pass.u,pass.v) == false) return false;
        board a = assume_move(pass);
        return !a.is_check(side);
    }

    vector<vector<bool>> get_all_attacking_squares(int side){
        vector<vector<bool>> atk(9, vector<bool>(9, false));
        for (int i = 1; i<=8;i++) {
            for (int j = 1; j<=8;j++) {
                if (s[i][j]*side <= 0) continue;
                int type = abs(s[i][j]);

                if (type == 6){
                    for (int dc : {-1, 1}) {
                        if (in_bounds(i + side, j + dc) and s[i+side][j+dc]*side <= 0) atk[i + side][j + dc] =true;
                    }
                }
                else{
                    for (auto [dr, dc] : directional[type]) {
                        for (int r = i+dr, c=j+dc; in_bounds(r, c); r+= dr,c+= dc) {
                            if(s[r][c]*side <= 0)atk[r][c]=true;
                            if (s[r][c] != 0 or is_slide[type] == false) break;
                        }
                    }
                }
            }
        }
        return atk;
    }

    vector<valid_move> get_all_moves(int side){
        vector<valid_move> pass;
        for (int i = 1; i<=8;i++) {
            for (int j = 1; j<=8;j++) {
                if (s[i][j]*side <= 0) continue;
                int type = abs(s[i][j]);

                if (type == 6){
                    if (test_move({i,j,i+side,j},side)==true and s[i+side][j]==0 )pass.push_back({i,j,i+side,j});
                    for (int dc : {-1, 1}) {
                        if (test_move({i,j,i+side,j+dc},side)==true and s[i+side][j+dc]*side<0) pass.push_back({i,j,i+side,j+dc});
                    }
                    if ( (side == 1 and i==2) or (side==-1 and i==7) ){
                        if (test_move({i,j,i+side*2,j},side)==true and s[i+side*2][j]==0 )pass.push_back({i,j,i+side*2,j});
                    }
                }

                else{
                    for (auto [dr, dc] : directional[type]) {
                        for (int r = i+dr, c=j+dc; in_bounds(r, c); r+= dr,c+= dc) {

                            if (test_move({i,j,r,c},side)==true and s[r][c]*side <= 0)pass.push_back({i,j,r,c});

                            if (s[r][c] != 0 or is_slide[type] == false) break;
                        }
                    }
                }
            }
        }
        return pass;
    }

    bool is_checkmate(int side){
        vector<valid_move>mvs = get_all_moves(side);
        bool check = is_check(side);
        if (mvs.size()==0 and check==true)return true;
        return false;
    }
    bool is_stale(int side){
        vector<valid_move>mvs = get_all_moves(side);
        bool check = is_check(side);
        if (mvs.size()==0 and check==false)return true;
        return false;
    }
    pair<valid_move,float> get_best_move(board& cur, int depth, int side,float alpha = -999.0f, float beta = 999.0f){
        if (depth==0) return {{-1,-1,-1,-1},cur.rating()};
        valid_move choice = {-1,-1,-1,-1};
        float best_rating = -999.0f*cur.turn;
        vector<valid_move>mvs = cur.get_all_moves(cur.turn);
        if (mvs.empty()){
            return {{-1, -1, -1, -1}, cur.is_check(cur.turn) ? (-999.0f * cur.turn) : 0.0f};
        }

        for (valid_move&m:mvs){
            board b = cur.assume_move(m);
            pair<valid_move,float> ret = cur.get_best_move(b,depth-1,cur.turn*-1,alpha,beta);
            if (cur.turn==-1){
                if (best_rating>ret.second){
                    best_rating = ret.second;
                    choice = m;
                }
                beta = min(beta, best_rating);
                if (alpha >= beta) break;
            }
            else{
                if (best_rating<ret.second){
                    best_rating = ret.second;
                    choice = m;
                }
                alpha = max(alpha, best_rating);
                if (alpha >= beta) break;
            }
        }
        return {choice,best_rating};
    }
};

int main()
{
    ///ALL APIs ARE CALLABLE
//  board b;
//    while(true){
//        cout<<b.rating()<<" ";
//        ((b.get_best_move(b,4,b.turn)).first).output();
//        int i,j,u,v;
//        cin>>i>>j>>u>>v;
//        b = b.assume_move({i,j,u,v});
//        if (b.is_checkmate(b.turn)==true)return 0;
//    }


    //initialize the board
    board b;
    //get the best move (depth >5 = explode)
    pair<valid_move,float> best_move = b.get_best_move(b,3,b.turn);
    best_move.first.output();
    //moves something
    b = b.assume_move(best_move.first);
    //get rating
    float rating = b.rating();
    //get all moves
    vector<valid_move> mvs = b.get_all_moves(b.turn);
}
