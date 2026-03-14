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
		int indexed_node_count = 0;
		for (; current_node_index < next_row_index && current_node_index < btree_nodes.size(); ++current_node_index) {
			if (btree_nodes[current_node_index] != "null") {
				row_nodes.push_back(btree_nodes[current_node_index]);
			}
			++indexed_node_count;
		}
		res.push_back(row_nodes);
		next_row_index += 2 * indexed_node_count;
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
		for (; current_node_index < next_row_index && current_node_index < btree_nodes.size(); ++current_node_index) {
			if (btree_nodes[current_node_index] != "null") {
				row_nodes.push_back(btree_nodes[current_node_index]);
			}
		}
		res.push_back(row_nodes);
		next_row_index += 2 * row_nodes.size();
	}
	return res;
}


static string stringify_breadth_first_search(const vector<vector<string>>& breadth_first_gen) {
	if (breadth_first_gen.empty()) {
		return "[]";
	}

	string res = "[";
	for (vector<string> row : breadth_first_gen) {
		res += "[";
		for (string node : row) {
			res += node + ",";
		}
		res.pop_back();
		res += "],";
	}
	res.pop_back();
	res += "]";
	return res;
}


/*
* A btree root string is 'null stripped' by removing all 'null' nodes that have a 'null' parent node.
* A null stripped btree root string implies that the subsequent row consists of at most 
* twice the number of not 'null' nodes in the current row.
*/
int main() {
	
	// Test 1: expected output = [[3],[9,20],[15,7],[2,4,6]]
	string btree_root1 = "[3,9,20,null,null,15,7,null,null,null,null,2,4,null,6]";
	vector<string> res = tokenize_btree(btree_root1);
	cout << "Input btree root:\t" << btree_root1 << '\n';

	vector<vector<string>> gen_res = breadth_first_gen(res);
	string expected_output = "[[3],[9,20],[15,7],[2,4,6]]";
	string output = stringify_breadth_first_search(gen_res);
	cout << "Expected output:\t" << expected_output << "\nActual output:\t\t" << output << "\n" << "Match expected output:\t" << (output == expected_output ? "True" : "False") << "\n\n";
	

	// Test 2: expected output = [[3],[9,20],[15,7],[2,4,6]]
	string btree_root1_null_stripped = "[3,9,20,null,null,15,7,2,4,null,6]";
	res = tokenize_btree(btree_root1_null_stripped);
	cout << "Input btree root (null stripped):\t" << btree_root1_null_stripped << '\n';

	gen_res = breadth_first_gen_null_stripped(res);
	expected_output = "[[3],[9,20],[15,7],[2,4,6]]";
	output = stringify_breadth_first_search(gen_res);
	cout << "Expected output:\t" << expected_output << "\nActual output:\t\t" << output << "\n" << "Match expected output:\t" << (output == expected_output ? "True" : "False") << "\n\n";


	// Test 3: expected output = [[1]]
	string btree_root2 = "[1]";
	res = tokenize_btree(btree_root2);
	cout << "Input btree root:\t" << btree_root2 << '\n';

	gen_res = breadth_first_gen(res);
	expected_output = "[[1]]";
	output = stringify_breadth_first_search(gen_res);
	cout << "Expected output:\t" << expected_output << "\nActual output:\t\t" << output << "\n" << "Match expected output:\t" << (output == expected_output ? "True" : "False") << "\n\n";


	// Test 4: expected output = []
	string btree_root3 = "[]";
	res = tokenize_btree(btree_root3);
	cout << "Input btree root:\t" << btree_root3 << '\n';

	gen_res = breadth_first_gen(res);
	expected_output = "[]";
	output = stringify_breadth_first_search(gen_res);
	cout << "Expected output:\t" << expected_output << "\nActual output:\t\t" << output << "\n" << "Match expected output:\t" << (output == expected_output ? "True" : "False") << "\n\n";
}

