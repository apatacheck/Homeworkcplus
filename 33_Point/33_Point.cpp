#include <iostream>
#include <vector>
#include <utility>   // std::pair
#include <algorithm> // remove_if, count_if, min_element, copy_if, stable_sort, for_each
#include <iterator>  // std::back_inserter
#include <windows.h>

using namespace std;
using Point = pair<int, int>; // first = x, second = y

long long dist_sq(const Point& p) {
    return 1LL * p.first * p.first + 1LL * p.second * p.second;
}

// Вывод через std::for_each
void print_points(const vector<Point>& pts) {
    for_each(pts.begin(), pts.end(), [](const Point& p) {
        cout << "(" << p.first << "; " << p.second << ") ";
    });
    cout << "\n";
}

// а) Удалить все точки из IV четверти (x > 0 и y < 0) — std::remove_if + erase
void remove_fourth_quadrant(vector<Point>& pts) {
    auto new_end = remove_if(pts.begin(), pts.end(), [](const Point& p) {
        return p.first > 0 && p.second < 0;
    });
    pts.erase(new_end, pts.end());
}

// б) Подсчитать количество точек на прямой y = x — std::count_if
int count_on_diagonal(const vector<Point>& pts) {
    return count_if(pts.begin(), pts.end(), [](const Point& p) {
        return p.first == p.second;
    });
}

// в) Найти все наименее удалённые от (0, 0) точки — std::min_element + std::copy_if
vector<Point> find_closest_points(const vector<Point>& pts) {
    vector<Point> res;
    if (pts.empty()) return res;

    auto min_it = min_element(pts.begin(), pts.end(), [](const Point& a, const Point& b) {
        return dist_sq(a) < dist_sq(b);
    });
    long long min_d = dist_sq(*min_it);

    copy_if(pts.begin(), pts.end(), back_inserter(res), [min_d](const Point& p) {
        return dist_sq(p) == min_d;
    });
    return res;
}

// г) Расположить в порядке убывания x, не меняя порядок точек с одинаковым x — std::stable_sort
void sort_by_x_desc(vector<Point>& pts) {
    stable_sort(pts.begin(), pts.end(), [](const Point& a, const Point& b) {
        return a.first > b.first;
    });
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    vector<Point> points = {
        {2, 2}, {3, -4}, {-1, 1}, {0, 0}, {5, -1}, {-2, -2}, {2, 5}, {1, -1}
    };

    cout << "Исходные точки:\n";
    print_points(points);

    // а)
    remove_fourth_quadrant(points);
    cout << "\nа) После удаления точек из IV четверти:\n";
    print_points(points);

    // б)
    int cnt = count_on_diagonal(points);
    cout << "\nб) Количество точек на прямой y = x: " << cnt << "\n";

    // в)
    vector<Point> closest = find_closest_points(points);
    cout << "\nв) Наименее удалённые от (0, 0) точки:\n";
    print_points(closest);

    // г)
    sort_by_x_desc(points);
    cout << "\nг) После сортировки по убыванию x:\n";
    print_points(points);

    return 0;
}