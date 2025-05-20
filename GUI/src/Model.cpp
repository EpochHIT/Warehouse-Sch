#include "Model.hpp"
#include "TextureManager.hpp"
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Model::Model()
{
}

Model::~Model()
{
    // 清理OpenGL资源
    for (const auto &mesh : m_meshes)
    {
        glDeleteVertexArrays(1, &mesh.VAO);
        glDeleteBuffers(1, &mesh.VBO);
        glDeleteBuffers(1, &mesh.EBO);
    }
}

bool Model::load(const std::string &path, const std::string &texturePath)
{
    // TODO: 实现从文件加载模型
    if (!texturePath.empty())
    {
        setTexture(texturePath);
    }
    return true;
}

void Model::render(GLuint shaderProgram) const
{
    for (const auto &mesh : m_meshes)
    {
        // 绑定纹理
        if (mesh.textureId != 0)
        {
            TextureManager::getInstance().bindTexture(mesh.textureId);
        }

        // 渲染网格
        glBindVertexArray(mesh.VAO);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(mesh.indices.size()), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
}

Model::Mesh Model::createMesh(const std::vector<Vertex> &vertices, const std::vector<unsigned int> &indices, const std::string &texturePath)
{
    Mesh mesh;
    mesh.vertices = vertices;
    mesh.indices = indices;

    // 加载纹理
    if (!texturePath.empty())
    {
        mesh.textureId = TextureManager::getInstance().loadTexture(texturePath);
    }
    else
    {
        mesh.textureId = 0;
    }

    setupMesh(mesh);
    return mesh;
}

void Model::merge(const Model &other, const glm::mat4 &transform)
{
    // 获取当前模型的顶点数量，用于调整索引
    size_t vertexOffset = 0;
    for (const auto &mesh : m_meshes)
    {
        vertexOffset += mesh.vertices.size();
    }

    // 合并每个网格
    for (const auto &otherMesh : other.m_meshes)
    {
        Mesh newMesh;

        // 变换并添加顶点
        for (const auto &vertex : otherMesh.vertices)
        {
            Vertex transformedVertex = vertex;

            // 变换位置
            glm::vec4 transformedPos = transform * glm::vec4(vertex.position, 1.0f);
            transformedVertex.position = glm::vec3(transformedPos);

            // 变换法线（只考虑旋转部分）
            glm::mat3 normalMatrix = glm::mat3(glm::transpose(glm::inverse(transform)));
            transformedVertex.normal = glm::normalize(normalMatrix * vertex.normal);

            newMesh.vertices.push_back(transformedVertex);
        }

        // 调整并添加索引
        for (unsigned int index : otherMesh.indices)
        {
            newMesh.indices.push_back(index + static_cast<unsigned int>(vertexOffset));
        }

        // 复制纹理ID
        newMesh.textureId = otherMesh.textureId;

        // 设置新的网格
        setupMesh(newMesh);
        m_meshes.push_back(newMesh);

        // 更新顶点偏移量
        vertexOffset += otherMesh.vertices.size();
    }
}

void Model::setTexture(const std::string &texturePath)
{
    GLuint textureId = TextureManager::getInstance().loadTexture(texturePath);
    for (auto &mesh : m_meshes)
    {
        mesh.textureId = textureId;
    }
}

void Model::setupMesh(Mesh &mesh)
{
    // 生成并绑定VAO
    glGenVertexArrays(1, &mesh.VAO);
    glGenBuffers(1, &mesh.VBO);
    glGenBuffers(1, &mesh.EBO);

    glBindVertexArray(mesh.VAO);

    // 绑定顶点数据
    glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(Vertex), mesh.vertices.data(), GL_STATIC_DRAW);

    // 绑定索引数据
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.indices.size() * sizeof(unsigned int), mesh.indices.data(), GL_STATIC_DRAW);

    // 设置顶点属性指针
    // 位置
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)0);
    glEnableVertexAttribArray(0);

    // 法线
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);

    // 纹理坐标
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, texCoords));
    glEnableVertexAttribArray(2);

    // 解绑
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}