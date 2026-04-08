#include "LoadImages.h"
#include "ParceBinaries.h"
#include <vector>
#include <string>

int main() {
    try {
        // 1. Definir las rutas base para no repetir código
        std::string base_path = "C:/Users/elbuh/Documents/dataSets/GS/360_extra_scenes/flowers/";
        std::string sparse_path = base_path + "sparse/0/";
        std::string images_folder = base_path + "images/";

        // 2. Cargar metadatos de las cámaras (lentes)
        std::vector<Camera> cameras = readColmapCameras(sparse_path + "cameras.bin");
        std::cout << "Camaras cargadas: " << cameras.size() << std::endl;

        // 3. Cargar poses y nombres de imágenes desde images.bin
        std::vector<ImagePose> image_poses = readColmapImages(sparse_path + "images.bin");
        std::cout << "Metadatos de imagenes cargados: " << image_poses.size() << std::endl;

        // 4. Preparar el dispositivo (GPU o CPU) y el contenedor de tensores
        torch::Device device(torch::cuda::is_available() ? torch::kCUDA : torch::kCPU);
        std::vector<torch::Tensor> image_tensors;

        std::cout << "Iniciando carga de imagenes a " << (device.is_cuda() ? "CUDA" : "CPU") << "...\n";

        // 5. Bucle para cargar todas las imágenes
        for (const auto& pose : image_poses) {
            // Unir la ruta de la carpeta con el nombre exacto extraído del .bin
            std::string full_image_path = images_folder + pose.name;

            std::cout << "Cargando: " << pose.name << " ... ";

            // Cargar imagen a tensor
            torch::Tensor img_tensor = loadImageWithOpenCV(full_image_path);

            // Mover a la GPU (si hay CUDA) y guardarlo en la lista
            img_tensor = img_tensor.to(device);
            image_tensors.push_back(img_tensor);

            std::cout << "OK! [" << img_tensor.sizes() << "]" << std::endl;
        }

        std::cout << "\n¡Exito! " << image_tensors.size() << " imagenes cargadas en memoria." << std::endl;

    }
    catch (const std::exception& e) {
        std::cerr << "\nError crítico: " << e.what() << std::endl;
    }

    return 0;
}