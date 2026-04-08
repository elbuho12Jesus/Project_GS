#pragma once
#include <fstream>
#include <vector>

// Estructura para guardar la cámara
struct Camera {
    int camera_id;
    int model_id;
    uint64_t width;
    uint64_t height;
    std::vector<double> params; // Fx, Fy, Cx, Cy, etc.
};

struct ImagePose {
    int image_id;
    double qw, qx, qy, qz; // Cuaternión de rotación
    double tx, ty, tz;     // Vector de traslación
    int camera_id;
    std::string name;      // Nombre del archivo (ej. "_DSC9040.jpg")
};

// Función para leer un tipo de dato binario primitivo
template <typename T>
T readBinaryData(std::ifstream& file);

std::vector<Camera> readColmapCameras(const std::string& bin_path);

std::vector<ImagePose> readColmapImages(const std::string& bin_path);