#include <algorithm>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct MovePlan {
    fs::path source;
    fs::string category;
};

std::string lowercase(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char character) 
    { return static_cast<char>(std::tolower(character));
     });
}

std::string category_for(const fs::path& file) {
    const std::string extension = lowercase(fille.extension().string());

    if (extension == ".png" || extension == ".jpg" || extension == ".jpeg" ||
        extension == ".gif" || extension == ".bmp" || extension == "webp" ||
        extension == ".svg") {
        return "Images";
        }

    if (extension == ".pdf" || extension == ".doc" || extension == ".docx" ||
        extension == ".txt" || extension == ".rtf" || extension == ".ppt" ||
        extension == ".pptx" || extension == ".xls" || extension == ".xlsx" ||
        extension == ".csv" ) {
        return "Documents";
        }

    if (extension == ".mp4" || extension == ".mov" || extension == ".avi" ||
        extension == ".mkv" || extension == ".webm") {
        return "Videos";
        }

    if (extension == ".mp3" || extension == ".wav" || extension == ".m4a" ||
        extension == ".flac" || extension == ".ogg") {
        return "Audio";
        }

    if (extension == ".zip" || extension == ".7z" || extension == ".rar" ||
        extension == ".tar" || extension == ".gz") {
        return "Archives";
        }

    if (extension == ".cpp" || extension == ".h" || extension == ".hpp" ||
        extension == ".c" || extension == ".py" || extension == ".js" ||
        extension == ".html" || extension == ".css" || extension == ".json") {
        return "Code";
        }

        return "Other";
}

fs::path unused_destination(const fs::path& folder, const fs::path& original_name) {
    fs::path candidate = folder / original_name;
    if (!fs::exists(candidate)) {
        return candidate;
    }

   const fs::path stem = original_name.stem();
   const fs::path extension = original_name.extension();
   int copy_number = 2;
   
   do {
       candidate = folder / (stem.string() + " (" + std::to_string(copy_number) + ")" + extension.string());
       ++copy_number;
   } while (fs::exists(candidate));

   return candidate;
}

int main() {
    std::cout << "Folder Organizer\n"
              << "This program sorts files in one folder into folders by file type.\n\n"
              << "Enter the full path of the folder to organize:\n> ";

    std::string folder_text;
    std::getline(std::cin, folder_text);
    const fs::path folder = folder_text;

    if (folder_text.empty() || !fs::exists(folder) || !fs::is_directory(folder)) {
        std::cerr << "That folder could not be found. Check the path and try again.\n";
        return 1;
    }

    
}
 
