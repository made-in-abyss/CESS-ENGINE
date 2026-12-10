# CESS-ENGINE
A chess evaluation engine made directly in C++, wrote by hand.
Uses g++

//initialize the board<br>
board b;<br>
//get the best move (depth >5 = explode)<br>
pair<valid_move,float> best_move = b.get_best_move(b,3,b.turn);<br>
best_move.first.output();<br>
//moves something<br>
b = b.assume_move(best_move.first);<br>
//get rating<br>
float rating = b.rating();<br>
//get all moves<br>
vector<valid_move> mvs = b.get_all_moves(b.turn);<br>
