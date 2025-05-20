#ifndef MODEL_HPP
#define MODEL_HPP

#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <SFML/OpenGL.hpp>

/**
 * @brief 3D模型类
 * 用于加载和管理3D模型数据
 */
class Model
{
public:
    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 texCoords;
    };

    struct Mesh
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        GLuint VAO, VBO, EBO;
        GLuint textureId; // 纹理ID
    };

    Model() = default;
    ~Model();

    /**
     * @brief 加载模型
     * @param path 模型文件路径
     * @param texturePath 纹理文件路径
     * @return 是否加载成功
     */
    bool load(const std::string &path, const std::string &texturePath = "");

    /**
     * @brief 渲染模型
     * @param shaderProgram 着色器程序ID
     */
    void render(GLuint shaderProgram) const;

    /**
     * @brief 创建网格
     * @param vertices 顶点数据
     * @param indices 索引数据
     * @param texturePath 纹理文件路径
     * @return 创建的网格
     */
    Mesh createMesh(const std::vector<Vertex> &vertices, const std::vector<unsigned int> &indices, const std::string &texturePath = "");

    /**
     * @brief 合并模型
     * @param other 要合并的模型
     * @param transform 变换矩阵
     */
    void merge(const Model &other, const glm::mat4 &transform = glm::mat4(1.0f));

    /**
     * @brief 获取网格数量
     * @return 网格数量
     */
    size_t getMeshCount() const { return m_meshes.size(); }

    /**
     * @brief 获取指定网格
     * @param index 网格索引
     * @return 指定网格
     */
    const Mesh &getMesh(size_t index) const { return m_meshes[index]; }

    /**
     * @brief 设置纹理
     * @param texturePath 纹理文件路径
     */
    void setTexture(const std::string &texturePath);

private:
    std::vector<Mesh> m_meshes;

    /**
     * @brief 设置网格数据
     * @param mesh 网格引用
     */
    void setupMesh(Mesh &mesh);
};

#endif // MODEL_HPP