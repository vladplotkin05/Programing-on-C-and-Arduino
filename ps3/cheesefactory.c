// #include <stdio.h>
// #include <stdlib.h>
// #define SIZE 100


// void cheese() {
//     int count;
//     int count1;
//     scanf("%d   %d", &count, &count1);
//     if(count == 0) {
//         for(int i = 0; i < count1; i++) {
//             printf("%.6f\n", (float)(100 / count1));
//         }
//         return;
//     }
//     if(count1 == 1) {
//         printf("%.6f\n", (float)100.0);
//     }
// }


// int main() {
//     cheese();
//     return 0;
// }

// #include <stdio.h>
// #include <math.h>

// typedef struct {
//     double radius; // Змінено тип радіуса на double
//     int x, y, z;
// } Point;

// double cube_volume() {
//     return 1000000.0; // Повертає об'єм куба зі стороною 100 мм
// }

// double sphere_volume(double radius) { // Змінено тип радіуса на double
//     const double PI = 3.141592653589793;
//     return (4.0 / 3) * PI * pow(radius, 3);
// }

// double calculate_piece_volume(int num_holes, Point holes[], double cube_vol) {
//     double total_volume = cube_vol;
//     for (int i = 0; i < num_holes; i++) {
//         total_volume -= sphere_volume(holes[i].radius * 0.000001); // Перетворюємо радіус в метри
//     }
//     if (total_volume < 0)
//         return 0;
//     return total_volume;
// }

// void split_cheese(int num_pieces, int num_holes, Point holes[]) {
//     double cube_vol = cube_volume();
//     double remaining_volume = calculate_piece_volume(num_holes, holes, cube_vol);
//     if (remaining_volume <= 0) {
//         printf("Error \n");
//         return;
//     }
//     const double PI = 3.141592653589793;
//     for (int i = 0; i < num_pieces; i++) {
//         double piece_volume = remaining_volume / (num_pieces - i);
//         double piece_radius = cbrt((3 * piece_volume) / (4 * PI));
//         double piece_thickness = 2 * piece_radius;
//         printf("%.9f\n", piece_thickness);
//         remaining_volume -= sphere_volume(piece_radius);
//     }
// }

// int main() {
//     int n_holes, n_pieces;
//     scanf("%d %d", &n_holes, &n_pieces);
//     Point holes[n_holes];
//     for (int i = 0; i < n_holes; i++) {
//         scanf("%lf %d %d %d", &holes[i].radius, &holes[i].x, &holes[i].y, &holes[i].z); // Зчитуємо радіус як double
//     }

//     split_cheese(n_pieces, n_holes, holes);

//     return 0;
// }


// #include <stdio.h>
// #include <math.h>

// typedef struct {
//     double radius; // Змінено тип радіуса на double
//     int x, y, z;
// } Point;

// double cube_volume() {
//     return 1000000.0; // Повертає об'єм куба зі стороною 100 мм
// }

// double sphere_volume(double radius) { // Змінено тип радіуса на double
//     const double PI = 3.141592653589793;
//     return (4.0 / 3) * PI * pow(radius, 3);
// }

// double calculate_piece_volume(int num_holes, Point holes[], double cube_vol) {
//     double total_volume = cube_vol;
//     for (int i = 0; i < num_holes; i++) {
//         total_volume -= sphere_volume(holes[i].radius * 0.000001); // Перетворюємо радіус в метри
//     }
//     if (total_volume < 0)
//         return 0;
//     return total_volume;
// }

// void split_cheese(int num_pieces, int num_holes, Point holes[]) {
//     double cube_vol = cube_volume();
//     double remaining_volume = calculate_piece_volume(num_holes, holes, cube_vol);
//     if (remaining_volume <= 0) {
//         printf("Error \n");
//         return;
//     }
//     const double PI = 3.141592653589793;
//     for (int i = 0; i < num_pieces; i++) {
//         double piece_volume = remaining_volume / (num_pieces - i);
//         double piece_radius = cbrt((3 * piece_volume) / (4 * PI));
//         printf("%.9f\n", piece_radius * 2); // Замінено формулу для обчислення товщини
//         remaining_volume -= sphere_volume(piece_radius);
//     }
// }

// int main() {
//     int n_holes, n_pieces;
//     scanf("%d %d", &n_holes, &n_pieces);
//     Point holes[n_holes];
//     for (int i = 0; i < n_holes; i++) {
//         scanf("%lf %d %d %d", &holes[i].radius, &holes[i].x, &holes[i].y, &holes[i].z); // Зчитуємо радіус як double
//     }

//     split_cheese(n_pieces, n_holes, holes);

//     return 0;
// }
// #include <stdio.h>
// #include <math.h>

// typedef struct {
//     double radius;
//     int x, y, z;
// } Point;

// double cube_volume() {
//     return 1000000.0; // Об'єм куба зі стороною 100 мм
// }

// double sphere_volume(double radius) {
//     const double PI = 3.141592653589793;
//     return (4.0 / 3) * PI * pow(radius, 3);
// }

// double calculate_piece_volume(int num_holes, Point holes[], double cube_vol, int num_pieces) {
//     double total_volume = cube_vol;
//     for (int i = 0; i < num_holes; i++) {
//         total_volume -= sphere_volume(holes[i].radius);
//     }
//     return total_volume / num_pieces;
// }

// void split_cheese(int num_pieces, int num_holes, Point holes[]) {
//     double cube_vol = cube_volume();
//     double piece_volume = calculate_piece_volume(num_holes, holes, cube_vol, num_pieces);
//     if (piece_volume <= 0) {
//         printf("Error: Not enough cheese volume to split into specified number of pieces\n");
//         return;
//     }
//     const double PI = 3.141592653589793;
//     for (int i = 0; i < num_pieces; i++) {
//         double piece_radius = cbrt((3 * piece_volume) / (4 * PI));
//         printf("%.9f\n", piece_radius);
//     }
// }

// int main() {
//     int n_holes, n_pieces;
//     printf("Enter the number of holes and pieces: ");
//     if (scanf("%d %d", &n_holes, &n_pieces) != 2) {
//         printf("Error: Invalid input\n");
//         return 1;
//     }
//     Point holes[n_holes];
//     for (int i = 0; i < n_holes; i++) {
//         printf("Enter the radius and coordinates of hole %d: ", i + 1);
//         if (scanf("%lf %d %d %d", &holes[i].radius, &holes[i].x, &holes[i].y, &holes[i].z) != 4) {
//             printf("Error: Invalid input\n");
//             return 1;
//         }
//     }

//     split_cheese(n_pieces, n_holes, holes);

//     return 0;
// }

