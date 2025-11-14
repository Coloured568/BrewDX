#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include "helpers.hpp"

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Usage: bdk install/remove [URL/package]\n";
        return 1;
    }

    if (strcmp(argv[1], "install") == 0) {
        std::string url = argv[2];
        std::string filename = filename_from_url(url);

        std::cout << "Downloading package: " << filename << "...\n";
        std::string cmd = "wget " + url + " -O " + filename;
        if (system(cmd.c_str()) != 0) {
            std::cerr << "Download failed!\n";
            return 1;
        }

        // Create a temporary folder
        std::string tmp_folder = "/tmp/bdk_tmp";
        fs::create_directory(tmp_folder);

        std::cout << "Extracting package...\n";
        std::string extract_cmd = "tar -xzf " + filename + " -C " + tmp_folder;
        if (system(extract_cmd.c_str()) != 0) {
            std::cerr << "Extraction failed!\n";
            return 1;
        }

        std::cout << "Running install script from: " << tmp_folder << "\n";

        std::string install_cmd = "cd " + tmp_folder + " && chmod +x ./install.sh && ./install.sh";
        if (system(install_cmd.c_str()) != 0) {
            std::cerr << "Installation failed!\n";
            return 1;
        }

        // Cleanup
        fs::remove_all(tmp_folder);
        fs::remove(filename);

        std::cout << "Package installed successfully!\n";

    }
    if(strcmp(argv[1], "remove") == 0) {
        std::string package = argv[2];
	std::string removecmd = "rm -rf /usr/local/bin/" + package + " && rm -rf /usr/local/share" + package;
        system(removecmd.c_str());
	std::cout << "removed: " << package << "\n"; 
    }
    else {
        std::cout << "Usage: bdk install/remove [URL/package]\n";
    }

    return 0;
}
 
