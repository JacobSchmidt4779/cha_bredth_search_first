#include <iostream>
#include <string>
#include <vector>
#include <regex>
#include <cmath>

using namespace std;

static vector<string> tokenize_btree(const string& btree_root) {
	vector<string> res;
	regex btree_regex("(\\d+|null)", regex_constants::syntax_option_type::ECMAScript);
	sregex_iterator itr = sregex_iterator(btree_root.begin(), btree_root.end(), btree_regex);
	for (; itr != sregex_iterator(); ++itr) {
		smatch match = *itr;
		res.push_back(match.str());
	}
	return res;
}


static vector<vector<string>> breadth_first_gen(const vector<string>& btree_nodes) {
	vector<vector<string>> res;
	if (btree_nodes.empty()) {
		return res;
	}
	
	int current_node_index = 0;
	int next_row_index = 1;
	while (current_node_index < btree_nodes.size()) {
		vector<string> row_nodes;
		for (; current_node_index < next_row_index && current_node_index < btree_nodes.size(); ++current_node_index) {
			row_nodes.push_back(btree_nodes[current_node_index]);
		}
		res.push_back(row_nodes);
		next_row_index += 2 * row_nodes.size();
	}
	return res;
}


static vector<vector<string>> breadth_first_gen_null_stripped(const vector<string>& btree_nodes) {
	vector<vector<string>> res;
	if (btree_nodes.empty()) {
		return res;
	}

	int current_node_index = 0;
	int next_row_index = 1;
	while (current_node_index < btree_nodes.size()) {
		vector<string> row_nodes;
		int nnull_node_count = 0;
		for (; current_node_index < next_row_index && current_node_index < btree_nodes.size(); ++current_node_index) {
			if (btree_nodes[current_node_index] != "null") {
				++nnull_node_count;
			}
			row_nodes.push_back(btree_nodes[current_node_index]);
		}
		res.push_back(row_nodes);
		next_row_index += 2 * nnull_node_count;
	}
	return res;
}


static string stringify_breadth_first_search(const vector<vector<string>>& breadth_first_gen) {
	if (breadth_first_gen.empty()) {
		return "[]";
	}

	string res = "[ ";
	for (vector<string> row : breadth_first_gen) {
		res += "[";
		for (string node : row) {
			res += node + ",";
		}
		res.pop_back();
		res += "], ";
	}
	res.pop_back();
	res.pop_back();
	res += " ]";
	return res;
}


/*
* A btree root string is 'null stripped' by removing all 'null' nodes that have a 'null' parent node.
* A null stripped btree root string implies that the subsequent row consists of at most 
* twice the number of not 'null' nodes in the current row.
*/
int main() {
	string btree_root1 = "[3,9,20,null,null,15,7,null,null,null,null,2,4,null,6]";
	string btree_root1_null_stripped = "[3,9,20,null,null,15,7,2,4,null,6]";
	string btree_root2 = "[1]";
	string btree_root3 = "[]";
	
	vector<string> res = tokenize_btree(btree_root1);
	cout << "Input btree root: " << btree_root1 << '\n';
	vector<vector<string>> gen_res = breadth_first_gen(res);
	//cout << "\tBreadth first gen:\n";
	//for (vector<string> target : gen_res) {
	//	cout << "\t\t[";
	//	for (string node : target) {
	//		cout << node << ",";
	//	}
	//	cout << "\b]\n";
	//}
	cout << "Output: " << stringify_breadth_first_search(gen_res) << "\n\n";
	
	cout << "Input btree root: " << btree_root1_null_stripped << '\n';
	res = tokenize_btree(btree_root1_null_stripped);
	gen_res = breadth_first_gen_null_stripped(res);
	//cout << "\tBreadth first gen (null stripped):\n";
	//for (vector<string> target : gen_res) {
	//	cout << "\t\t[";
	//	for (string node : target) {
	//		cout << node << ",";
	//	}
	//	cout << "\b]\n";
	//}
	cout << "Output (null stripped): " << stringify_breadth_first_search(gen_res) << "\n\n";

	cout << "Input btree root: " << btree_root2 << '\n';
	res = tokenize_btree(btree_root2);
	gen_res = breadth_first_gen_null_stripped(res);
	cout << "Output: " << stringify_breadth_first_search(gen_res) << "\n\n";

	cout << "Input btree root: " << btree_root3 << '\n';
	res = tokenize_btree(btree_root3);
	gen_res = breadth_first_gen_null_stripped(res);
	cout << "Output: " << stringify_breadth_first_search(gen_res) << "\n\n";
}

