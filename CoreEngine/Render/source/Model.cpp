#include <Render/includes/Model.h>
#include <Render/includes/VertexArrayObject.h>
#include <Render/includes/VertextBufferObject.h>
#include <Render/includes/ElementBufferObject.h>
#include <Core/includes/Engine.h>
#include <Render/includes/Render.h>
#include <Render/includes/RenderDevice.h>
#include <Render/includes/Texture.h>
#include <glad/glad.h>
#include <assimp/DefaultLogger.hpp>

namespace CoreEngine
{
	namespace Render
	{
		Model::~Model()
		{
			if (m_HasLoadModel)
			{
				ClearModel();
			}
		}

		Model::Model(Model&& Other)
		{
			m_EBO = std::move(Other.m_EBO);
			m_Indeces = std::move(Other.m_Indeces);
			m_Textures = std::move(Other.m_Textures);
			m_VAO = std::move(Other.m_VAO);
			m_VBO = std::move(Other.m_VBO);
			m_Vertices = std::move(Other.m_Vertices);
			m_HasLoadModel = Other.m_HasLoadModel;
			m_HandleVBO = Other.m_HandleVBO;
			m_HandleEBO = Other.m_HandleEBO;
			m_HandleVAO = Other.m_HandleVAO;

			Other.m_HasLoadModel = false;
			Other.m_HandleVBO.Invalide();
			Other.m_HandleEBO.Invalide();
			Other.m_HandleVAO.Invalide();
		}

		Model::Model()
		{
			m_HasLoadModel = false;
			m_VAO = VertexArrayObject::CreateVertexObject();
			m_VBO = VertexBufferObject::CreateVertexBufferObject();
			m_EBO = ElementBufferObject::CreateElementBuffer();
		}

		Model* Model::CreateModel()
		{
			return new Model;
		}

		void Model::ClearModel()
		{
			if (!m_HasLoadModel) return;

			m_Vertices.clear();
			m_Indeces.clear();
			m_Textures.clear();

			auto& Device = Engine::Get()->GetRenderDevice();
			Device->DeleteVAO(m_HandleVAO);
			Device->DeleteVBO(m_HandleVBO);
			Device->DeleteEBO(m_HandleEBO);
			m_HasLoadModel = false;
			// m_VAO->DeleteVertexObject();
			// m_VBO->DeleteBuffer();
		}

		void Model::SetupModel(aiMesh* Mesh, const aiScene* Scene, const SpecificationVertexData& Data)
		{
			if (m_HasLoadModel)
			{
				ClearModel();
			}

			for (int64 i = 0; i < Mesh->mNumVertices; i++)
			{
				Vertex vertex;
				aiVector3D& Location = Mesh->mVertices[i];
				vertex.Position.SetX(Location.x);
				vertex.Position.SetY(Location.y);
				vertex.Position.SetZ(Location.z);

				vertex.Normal = FVector(0.0f);

				/*aiVector3D& Normals = Mesh->mNormals ? Mesh->mNormals[i] : aiVector3D(0, 1, 0);

				vertex.Normal.SetX(Normals.x);
				vertex.Normal.SetX(Normals.y);
				vertex.Normal.SetX(Normals.z);*/

				// EG_LOG(CORE, ELevelLog::INFO, "Vertex {0}, {1}, {2} Normal {3}, {4}, {5}", vertex.Position.GetX(), vertex.Position.GetY(),
				// vertex.Position.GetZ(), vertex.Normal.GetX(), vertex.Normal.GetY(), vertex.Normal.GetZ());

				if (Mesh->mTextureCoords[0])
				{
					vertex.TexCoord.x = Mesh->mTextureCoords[0][i].x;
					vertex.TexCoord.y = Mesh->mTextureCoords[0][i].y;
				}
				else
				{
					vertex.TexCoord = FVector2(0.0f, 0.0f);
				}
				vertex.ID = Data.ObjectID;

				m_Vertices.emplace_back(vertex);
			}

			for (int64 i = 0; i < Mesh->mNumFaces; i++)
			{
				aiFace& Face = Mesh->mFaces[i];
				for (int64 j = 0; j < Face.mNumIndices; j++)
				{
					m_Indeces.emplace_back(Face.mIndices[j]);
				}
			}

			// Generation normals
			uint64 IndecesSize = m_Indeces.size();
			if (IndecesSize > 2)
			{
				for (int64 i = 0; i < IndecesSize; i += 3)
				{
					int32 First = m_Indeces[i];
					int32 Second = m_Indeces[i + 1];
					int32 Third = m_Indeces[i + 2];

					FVector& FirstVertex = m_Vertices[First].Position;
					FVector& SecondVertex = m_Vertices[Second].Position;
					FVector& ThirdVertex = m_Vertices[Third].Position;

					FVector OneEdge = SecondVertex - FirstVertex;
					FVector TwoEdge = ThirdVertex - FirstVertex;

					FVector normal = OneEdge.Cross(TwoEdge).SafeNormalize();
					m_Vertices[First].Normal += normal;
					m_Vertices[Second].Normal += normal;
					m_Vertices[Third].Normal += normal;
				}
			}

			for (int64 i = 0; i < m_Vertices.size(); i++)
			{
				if (m_Vertices[i].Normal.LengthSquared() > 0.0f)
				{
					m_Vertices[i].Normal.SafeNormalize();
				}
				else
				{
					m_Vertices[i].Normal = FVector(0, 1, 0);
				}
			}

			// Better way to everyone element has 4 bytes or equal count of bytes
			const int32 CountFloat = sizeof(m_Vertices[0]) / sizeof(float); // 3 pos, 3 normal, 2 texcoord

			auto& Device = Engine::Get()->GetRender()->GetRenderDevice();

			m_HandleVBO = Device->CreateBuffer(EBufferTargetType::VERTEX_BUFFER, m_Vertices.data(), m_Vertices.size() * CountFloat, ETypeData::FLOAT,
											   ETypeStorageDraw::STATIC);
			m_HandleEBO =
				Device->CreateBuffer(EBufferTargetType::ELEMENT_BUFFER, m_Indeces.data(), m_Indeces.size(), ETypeData::UNSIGNED_INT, ETypeStorageDraw::STATIC);

			// clang-format off
			static DArray<Turple<uint32, uint32, uint32, ETypeData, uint32>> Attributs = {
				{0, 3, static_cast<uint32>(sizeof(Vertex)), ETypeData::FLOAT, 0},
				{1, 3, static_cast<uint32>(sizeof(Vertex)), ETypeData::FLOAT, 12},
				{2, 2, static_cast<uint32>(sizeof(Vertex)), ETypeData::FLOAT, 24},
				{3, 1, static_cast<uint32>(sizeof(Vertex)), ETypeData::INT, 32}};
			// clang-format on

			m_HandleVAO = Device->CreateVAO(m_HandleVBO, m_HandleEBO, Attributs);
			m_HasLoadModel = true;

			/*m_VAO->CreateVertexArray();
			m_VBO->CreateBuffer(m_Vertices.data(), m_Vertices.size() * CountFloat, ETypeData::FLOAT, ETypeStorageDraw::STATIC, *m_VAO.get());
			m_EBO->CreateBuffer(m_Indeces.data(), m_Indeces.size(), ETypeData::UNSIGNED_INT, ETypeStorageDraw::STATIC, *m_VAO.get());*/
			std::cout << offsetof(Vertex, Vertex::TexCoord) << std::endl;

			/*m_VAO->SetupIntorprit(0, 3, 9, ETypeData::FLOAT, *m_VBO.get());
			m_VAO->SetupIntorprit(1, 3, 9, ETypeData::FLOAT, *m_VBO.get(), 3);
			m_VAO->SetupIntorprit(2, 2, 9, ETypeData::FLOAT, *m_VBO.get(), 6);
			m_VAO->SetupIntorprit(3, 1, 9, ETypeData::INT, *m_VBO.get(), 8);*/
		}

		const DArray<uint32>& Model::GetIndeces() const
		{
			return m_Indeces;
		}

		const RHI::HandleVAO& Model::GetVertexArrayObject() const
		{
			return m_HandleVAO;
		}

	} // namespace Render
} // namespace CoreEngine
