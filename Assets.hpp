#pragma once

#include <FrameWork/FrameWork.hpp>
#include <FrameWork/Dependencies/ImGui/imgui.h>

#include "Assets/FontInter.hpp"
#include "Assets/FontAwesome.hpp"

#include <d3d11.h>
#include <d3dx11.h>

namespace FrameWork
{
	namespace Assets
	{
		inline ImFont* InterBlack14 = nullptr;
		inline ImFont* InterBold12 = nullptr;
		inline ImFont* InterMedium12 = nullptr;
		inline ImFont* InterMedium14 = nullptr;
		inline ImFont* InterMedium16 = nullptr;

		inline ID3D11ShaderResourceView* Logo;

		void Initialize(ID3D11Device* Device);
	}
}