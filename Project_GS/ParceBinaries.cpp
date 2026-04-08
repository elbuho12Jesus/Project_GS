#include "ParceBinaries.h"

// Función para leer un tipo de dato binario primitivo
template <typename T>
T readBinaryData(std::ifstream& file) {
    T data;
    file.read(reinterpret_cast<char*>(&data), sizeof(T));
    return data;
}

std::vector<Camera> readColmapCameras(const std::string& bin_path) {
    std::ifstream file(bin_path, std::ios::binary);
    if (!file.is_open()) throw std::runtime_error("No se pudo abrir cameras.bin");

    uint64_t num_cameras = readBinaryData<uint64_t>(file);
    std::vector<Camera> cameras;

    for (uint64_t i = 0; i < num_cameras; ++i) {
        Camera cam;
        cam.camera_id = readBinaryData<int>(file);
        cam.model_id = readBinaryData<int>(file);
        cam.width = readBinaryData<uint64_t>(file);
        cam.height = readBinaryData<uint64_t>(file);

        // Dependiendo del model_id (Pinhole, Simple Radial, etc.), el número de parámetros cambia.
        // Asumiendo PINHOLE (model_id == 1), son 4 parámetros: fx, fy, cx, cy.
        int num_params = (cam.model_id == 1) ? 4 : 3;

        for (int p = 0; p < num_params; ++p) {
            cam.params.push_back(readBinaryData<double>(file));
        }
        cameras.push_back(cam);
    }
    return cameras;
}

std::vector<ImagePose> readColmapImages(const std::string& bin_path) {
    std::ifstream file(bin_path, std::ios::binary);
    if (!file.is_open()) throw std::runtime_error("No se pudo abrir images.bin");

    uint64_t num_images = readBinaryData<uint64_t>(file);
    std::vector<ImagePose> images;

    for (uint64_t i = 0; i < num_images; ++i) {
        ImagePose img;
        img.image_id = readBinaryData<int>(file);

        // Leer rotación (Cuaternión)
        img.qw = readBinaryData<double>(file);
        img.qx = readBinaryData<double>(file);
        img.qy = readBinaryData<double>(file);
        img.qz = readBinaryData<double>(file);

        // Leer traslación
        img.tx = readBinaryData<double>(file);
        img.ty = readBinaryData<double>(file);
        img.tz = readBinaryData<double>(file);

        img.camera_id = readBinaryData<int>(file);

        // Leer el nombre del archivo caracter por caracter hasta encontrar el terminador nulo '\0'
        char c;
        while (file.read(&c, 1) && c != '\0') {
            img.name += c;
        }

        // COLMAP también guarda puntos 2D observados en esta imagen.
        // Para Gaussian Splatting, usualmente ignoramos esta parte del archivo binario
        // pero DEBEMOS leerla para avanzar el puntero del archivo correctamente.
        uint64_t num_points2D = readBinaryData<uint64_t>(file);
        for (uint64_t j = 0; j < num_points2D; ++j) {
            readBinaryData<double>(file); // x
            readBinaryData<double>(file); // y
            readBinaryData<uint64_t>(file); // point3D_id
        }

        images.push_back(img);
    }
    return images;
}