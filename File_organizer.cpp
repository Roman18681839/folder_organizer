#include <algorithm>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct MovePlan {
    fs::path source;
    std::string category;
};

std::string lowercase(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    return text;
}

std::string category_for(const fs::path& file) {
    const std::string extension = lowercase(file.extension().string());

    if (extension == ".png" || extension == ".jpg" || extension == ".jpeg" ||
        extension == ".gif" || extension == ".bmp" || extension == ".webp" ||
        extension == ".svg") {
        return "Images";
    }

    if (extension == ".pdf" || extension == ".doc" || extension == ".docx" ||
        extension == ".txt" || extension == ".rtf" || extension == ".ppt" ||
        extension == ".pptx" || extension == ".xls" || extension == ".xlsx" ||
        extension == ".csv") {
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

   
   
   
   
   
   
   
   
   
   
    const fs::path output_folder = folder / "Organized by type";
    std::vector<MovePlan> plan;

    try {
        for (const fs::directory_entry& entry : fs::directory_iterator(folder)) {
            if (entry.path() == output_folder || !entry.is_regular_file()) {
                continue;
            }
            plan.push_back({entry.path(), category_for(entry.path())});
        }
    } catch (const fs::filesystem_error& error) {
        std::cerr << "Could not read that folder: " << error.what() << '\n';
        return 1;
    }

    if (plan.empty()) {
        std::cout << "There are no files to sort in that folder.\n";
        return 0;
    }

    std::cout << "\nPreview: these files will move into \"Organized by type\":\n";
    for (const MovePlan& item : plan) {
        std::cout << "  " << item.source.filename().string() << "  ->  "
                  << item.category << '\n';
    }

    std::cout << "\nMove these files now? Type Y to continue, anything else to cancel: ";
    std::string answer;
    std::getline(std::cin, answer);
    if (lowercase(answer) != "y") {
        std::cout << "Cancelled. No files were moved.\n";
        return 0;
    }

    try {
        for (const MovePlan& item : plan) {
            const fs::path category_folder = output_folder / item.category;
            fs::create_directories(category_folder);
            const fs::path destination = unused_destination(category_folder, item.source.filename());
            fs::rename(item.source, destination);
            std::cout << "Moved: " << item.source.filename().string()
                      << " -> " << item.category << '\n';
        }
    } catch (const fs::filesystem_error& error) {
        std::cerr << "A file could not be moved: " << error.what() << '\n';
        std::cerr << "Files already moved stay in the new folders; the rest were left alone.\n";
        return 1;
    }

    std::cout << "\nDone. Open the folder in File Explorer to see the new groups.\n";
    return 0;
}
