#include <fstream>
#include <iostream>
#include <sstream>
#include <filesystem>

#include "./include/nlohmann/json.hpp"
#include "./src/JCAAnalyser.hpp"
#include "./src/Constants.hpp"
#include "./include/Utils.hpp"
#include "./src/Translator.hpp"
#include "./include/cli11/CLI11.hpp"

using namespace SOL2CPN;
using namespace std;
namespace fs = std::filesystem;

static string read_all_text(const string& path) {
    ifstream in(path);
    if (!in) return {};
    ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

int main(int argc, char** argv){
	CLI::App app{"Sol2CPN - Translate Solidity AST JSON to CPN (.lna)"};

	string ast_json_file_name;
	string output_file_name;

	// Required flag: --json-ast <path>
    app.add_option("--ast-compact-json", ast_json_file_name, "Path to the ast compact json file")
        ->required()
        ->check(CLI::ExistingFile);

	// Optional flag: --output <path>
    app.add_option("--output", output_file_name, "Output .lna file path (optional - if omitted, writes next to input as <input_stem>.lna)");

	CLI11_PARSE(app, argc, argv);

	// Default output: same folder as input, same name, .lna
    if (output_file_name.empty()) {
        fs::path in(ast_json_file_name);
        output_file_name = (in.parent_path() / (in.stem().string() + ".lna")).string();
    }

	// Read input
    string ast_json_content = read_all_text(ast_json_file_name);
    if (ast_json_content.empty()) {
        cerr << "Error: could not read input file or it is empty: " << ast_json_file_name << "\n";
        return static_cast<int>(ErrorCode::JSON_AST_FILE_NOT_PROVIDED);
    }

	// Parse JSON
    nlohmann::json ast_json;
    try {
        ast_json = nlohmann::json::parse(ast_json_content);
    } catch (const std::exception& e) {
        cerr << "Error: JSON parse failed for " << ast_json_file_name << "\n"
                  << "Reason: " << e.what() << "\n";
        return static_cast<int>(ErrorCode::JSON_AST_FILE_PARSING_ERROR);
    }

	// Analyse + translate
    cout << "Start analysing AST JSON: " << ast_json_file_name << "\n";
    JCAAnalyser jca_analyser(ast_json);
    RootNodePtr root_node = jca_analyser.analyse();
    cout << "End analysis.\n";

    cout << "Start translating...\n";
    Translator nettranslator(root_node);
    string new_source = nettranslator.translate();
    cout << "End translation.\n";

	// Ensure output folder exists
    fs::path outp(output_file_name);
    if (!outp.parent_path().empty()) {
        std::error_code ec;
        fs::create_directories(outp.parent_path(), ec);
    }

	// Write output
    ofstream output_file_stream(output_file_name);
    if (!output_file_stream) {
        cerr << "Error: could not create output file: " << output_file_name << "\n";
        return static_cast<int>(ErrorCode::LNA_FILE_CREATION_ERROR);
    }

	output_file_stream << new_source;
    output_file_stream.close();

	cout << "LNA file generated: " << output_file_name << "\n";
    return static_cast<int>(ErrorCode::SUCCESS);
}
