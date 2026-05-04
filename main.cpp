#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

struct Movie {
    int id;
    string title;
    string description;
    int duration;
};

vector<Movie> movies;
vector<Movie> watchedList;
vector<Movie> toWatchList;

Movie parseMovie(string line) {
    Movie m;
    string idStr, durationStr;
    stringstream ss(line);

    getline(ss, idStr, '|');
    getline(ss, m.title, '|');
    getline(ss, m.description, '|');
    getline(ss, durationStr, '|');

    m.id = stoi(idStr);
    m.duration = stoi(durationStr);

    return m;
}

string movieToLine(Movie m) {
    return to_string(m.id) + "|" + m.title + "|" + m.description + "|" + to_string(m.duration);
}

void loadMoviesFromFile(string filename, vector<Movie>& list) {
    ifstream file(filename);
    string line;
    if (!file.is_open()) return;

    while (getline(file, line)) {
        if (!line.empty()) list.push_back(parseMovie(line));
    }
    file.close();
}

void saveMoviesToFile(string filename, vector<Movie> list) {
    ofstream file(filename);
    for (Movie m : list) file << movieToLine(m) << endl;
    file.close();
}

void showMovie(Movie m) {
    cout << "ID: " << m.id << endl;
    cout << "Title: " << m.title << endl;
    cout << "Description: " << m.description << endl;
    cout << "Duration: " << m.duration << " minutes" << endl;
    cout << "-----------------------------" << endl;
}

void showList(vector<Movie> list) {
    if (list.empty()) {
        cout << "The list is empty." << endl;
        return;
    }
    for (Movie m : list) showMovie(m);
}

Movie* findMovieById(vector<Movie>& list, int id) {
    for (int i = 0; i < list.size(); i++) {
        if (list[i].id == id) return &list[i];
    }
    return nullptr;
}

bool existsInList(vector<Movie> list, int id) {
    for (Movie m : list) if (m.id == id) return true;
    return false;
}

void addToWatchedList() {
    int id;
    cout << "Enter movie ID: ";
    cin >> id;

    Movie* movie = findMovieById(movies, id);
    if (!movie) {
        cout << "Movie not found" << endl;
        return;
    }

    watchedList.push_back(*movie);
    saveMoviesToFile("watched.txt", watchedList);
    cout << "Added to watched list" << endl;
}

void menu() {
    int choice;
    do {
        cout << "\n1. Show Movies\n2. Add to Watched\n0. Exit\nChoice: ";
        cin >> choice;

        switch(choice) {
            case 1: showList(movies); break;
            case 2: addToWatchedList(); break;
        }

    } while(choice != 0);
}

int main() {
    loadMoviesFromFile("movies.txt", movies);
    loadMoviesFromFile("watched.txt", watchedList);
    menu();
    return 0;
}
