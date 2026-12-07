export module Core.Functional.Function;

namespace forge
{
	export template <typename ReturnType, typename... ParameterTypes>
	class Function
	{
	public:

		template <ReturnType (*FunctionPointer)(ParameterTypes...)>
		static constexpr Function<ReturnType, ParameterTypes...> create()
		{
			Function function;
			function.set<FunctionPointer>();
			return function;
		}

		template <typename ClassType, ReturnType (ClassType::*MemberFunctionPointer)(ParameterTypes...)>
		static constexpr Function<ReturnType, ParameterTypes...> create(ClassType *classInstancePointer)
		{
			Function function;
			function.set<ClassType, MemberFunctionPointer>(classInstancePointer);
			return function;
		}

		constexpr Function() :
		mFunctionCallerPointer(nullptr),
		mMemberFunctionClassInstance(nullptr)
		{
		}

		constexpr ~Function()
		{
			mFunctionCallerPointer = nullptr;
			mMemberFunctionClassInstance = nullptr;
		}

		constexpr ReturnType operator()(ParameterTypes... parameters) const
		{
			return mFunctionCallerPointer(mMemberFunctionClassInstance, parameters...);
		}

		template <ReturnType (*FunctionPointer)(ParameterTypes...)>
		constexpr void set()
		{
			mFunctionCallerPointer = &this->nonMemberFunctionCaller<FunctionPointer>;
			mMemberFunctionClassInstance = nullptr;
		}

		template <typename ClassType, ReturnType (ClassType::*MemberFunctionPointer)(ParameterTypes...)>
		constexpr void set(ClassType *classInstancePointer)
		{
			mFunctionCallerPointer = &this->memberFunctionCaller<ClassType, MemberFunctionPointer>;
			mMemberFunctionClassInstance = classInstancePointer;
		}

		constexpr bool isValid() const
		{
			return mFunctionCallerPointer != nullptr;
		}

		constexpr void clear()
		{
			mFunctionCallerPointer = nullptr;
			mMemberFunctionClassInstance = nullptr;
		}

		friend constexpr bool operator==(const Function<ReturnType, ParameterTypes...> &function1, const Function<ReturnType, ParameterTypes...> &function2)
		{
			return (function1.mFunctionCallerPointer == function2.mFunctionCallerPointer) &&
				   (function1.mMemberFunctionClassInstance == function2.mMemberFunctionClassInstance);
		}

	private:

		typedef ReturnType (*FunctionCallerType)(void*, ParameterTypes...);

		template <ReturnType (*FunctionPointer)(ParameterTypes...)>
		static constexpr ReturnType nonMemberFunctionCaller(void *classInstancePointer, ParameterTypes... parameters)
		{
			return FunctionPointer(parameters...);
		}

		template <typename ClassType, ReturnType (ClassType::*MemberFunctionPointer)(ParameterTypes...)>
		static constexpr ReturnType memberFunctionCaller(void *classInstancePointer, ParameterTypes... parameters)
		{
			return (static_cast<ClassType*>(classInstancePointer)->*MemberFunctionPointer)(parameters...);
		}

		FunctionCallerType mFunctionCallerPointer;
		void *mMemberFunctionClassInstance;
	};
}