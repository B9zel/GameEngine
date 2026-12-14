#pragma once
#include <Events/include/Event.h>
#include <Core/includes/Dispatcher.h>
#include <Math/includes/Vector.h>

struct GLFWwindow;
struct GLFWcursor;

namespace CoreEngine
{

	class InputDevice
	{
	public:

		InputDevice() = default;
		virtual ~InputDevice() = default;

	public:

		static bool GetIsKeyPressed(uint32 key);
		static void SetMousePos(const DVector2& Pos);
		static bool GetIsButtonPressed(uint32 button);
		static bool GetIsButtonReleased(uint32 button);
		static void SetCursor(GLFWwindow* window, const int32 Type);
		static DVector2 GetMousePos();

		template<class Class>
		void AddBindEvent(MethodPtr<Class, void(Event&)>& ev)
		{
			m_dispatch.AddBind(ev);
		}

		template<class Class>
		void AddBindEvent(void(Class::* method)(Event&), Class* classOfMethod)
		{
			m_dispatch.AddBind(method, classOfMethod);
		}

		template<class Class>
		void RemoveEvent(void(Class::* method)(Event&), Class* classOfMethod)
		{
			m_dispatch.Remove(method, classOfMethod);
		}
		template<class Class>
		void RemoveEvent(MethodPtr<Class, void(Event&)>& ev)
		{
			m_dispatch.Remove(ev);
		}

		void InviteEvent(Event& event);

	private:

		Dispatcher<CoreEngine::Event&> m_dispatch;

		static BinaryTreeMap<int32, GLFWcursor*> TypeCursor;
	};



}