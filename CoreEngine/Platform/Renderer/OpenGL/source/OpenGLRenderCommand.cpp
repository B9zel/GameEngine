#define _SILENCE_ALL_MS_EXT_DEPRECATION_WARNINGS
#include "Platform/Renderer/OpenGL/include/OpenGLRenderCommand.h"
#include "Render/includes/VertexArrayObject.h"
#include "Platform/Renderer/OpenGL/include/OpenGLFramebufferArray.h"
#include "glad/glad.h"

namespace CoreEngine::Render::OpenGL
{
	void GLCmdDrawIndex::Execute(RenderDevice* Devise)
	{
		const uint32 ArrayObject = Devise->GetVAOID(VAOHand);
		if (!ArrayObject)
		{
			EG_LOG(RenderCommandLog, ELevelLog::ERROR, "Array object isn't valid");
			return;
		}
		glBindVertexArray(ArrayObject);

		glDrawElements(GL_TRIANGLES, CountIndex, GL_UNSIGNED_INT, nullptr);
		glBindVertexArray(0);
	}

	RenderCommand::ETypeCommand CoreEngine::Render::OpenGL::GLCmdDrawIndex::GetType() const
	{
		return ETypeCommand::DRAW_INDEX;
	}

	void GLCmdDrawIndex::Reset(const RHI::HandleVAO& Handle, const uint64 CountIndex, PredParams Pred)
	{
		this->CountIndex = CountIndex;
		this->VAOHand = Handle;
		this->Predicate = Pred;
	}

	void GLCmdSetUniform1i::Execute(RenderDevice* Devise)
	{
		Devise->SetUniform1i(Handle, NameParam, Value);
	}

	RenderCommand::ETypeCommand GLCmdSetUniform1i::GetType() const
	{
		return ETypeCommand::UNIFORM_1I;
	}

	void GLCmdSetUniform1i::Reset(const RHI::ShaderHandle Handle, const String NameOfParam, int64 Value)
	{
		this->Handle = Handle;
		this->NameParam = NameOfParam;
		this->Value = Value;
	}

	void GLCmdSetUniformMatrix4x4::Execute(RenderDevice* Devise)
	{
		Devise->SetUniformMatrix4x4(Handle, NameParam, Value);
	}

	RenderCommand::ETypeCommand GLCmdSetUniformMatrix4x4::GetType() const
	{
		return ETypeCommand::UNIFORM_MATRIX_4X4;
	}

	void GLCmdSetUniformMatrix4x4::Reset(const RHI::ShaderHandle Handle, const StringView NameOfParam, FMatrix4x4 Value)
	{
		this->Handle = Handle;
		this->NameParam = NameOfParam;
		this->Value = Value;
	}

	void GLCmdSetUniform1f::Execute(RenderDevice* Devise)
	{
		Devise->SetUniformFloat(Handle, NameParam, Value);
	}

	RenderCommand::ETypeCommand GLCmdSetUniform1f::GetType() const
	{
		return ETypeCommand::UNIFORM_1F;
	}

	void GLCmdSetUniform1f::Reset(const RHI::ShaderHandle Handle, const String NameOfParam, float Value)
	{
		this->Handle = Handle;
		this->NameParam = NameOfParam;
		this->Value = Value;
	}

	void GLCmdSetUniformVector3::Execute(RenderDevice* Devise)
	{
		Devise->SetUniformVec3(Handle, NameParam, Value);
	}

	RenderCommand::ETypeCommand GLCmdSetUniformVector3::GetType() const
	{
		return ETypeCommand::UNIFORM_VECTOR3;
	}

	void GLCmdSetUniformVector3::Reset(const RHI::ShaderHandle Handle, const StringView NameOfParam, FVector Value)
	{
		this->Handle = Handle;
		this->NameParam = NameOfParam;
		this->Value = Value;
	}

	void GLCmdBindFramebufferArray::Execute(RenderDevice* Devise)
	{
		Framebuffer->BindDepthLayar(Layer);
	}
	RenderCommand::ETypeCommand GLCmdBindFramebufferArray::GetType() const
	{
		return ETypeCommand::BIND_FRAMEBUFFER_ARRAY;
	}

	void GLCmdBindFramebufferArray::Reset(CoreEngine::Render::OpenGL::OpenGLFramebufferArray* Framebuffer, const uint32 Layer)
	{
		this->Framebuffer = Framebuffer;
		this->Layer = Layer;
	}

	void GLCmdClearColorAndDepth::Execute(RenderDevice* Devise)
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}
	RenderCommand::ETypeCommand GLCmdClearColorAndDepth::GetType() const
	{
		return ETypeCommand::CLEAR_COLOR_AND_DEPTH;
	}

	void GLCmdActivateDepthTexture::Execute(RenderDevice* Devise)
	{
		Framebuffer->ActivateDepthTexture();
	}
	RenderCommand::ETypeCommand GLCmdActivateDepthTexture::GetType() const
	{
		return ETypeCommand::ACTIVATE_TEXTURE_2D_ARRAY;
	}

	void GLCmdActivateDepthTexture::Reset(CoreEngine::Render::OpenGL::OpenGLFramebufferArray* Framebuffer)
	{
		this->Framebuffer = Framebuffer;
	}

	void GLCmdActivateLayerTexture::Execute(RenderDevice* Devise)
	{
		glActiveTexture(GL_TEXTURE0 + Layer);
	}
	RenderCommand::ETypeCommand GLCmdActivateLayerTexture::GetType() const
	{
		return ETypeCommand::ACTIVATE_LAYER_TEXTURE;
	}

	void GLCmdActivateLayerTexture::Reset(uint32 Layer)
	{
		this->Layer = Layer;
	}

} // namespace CoreEngine::Render::OpenGL
