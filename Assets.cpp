#include "Assets.hpp"

#include "Assets/ImagesBytes.hpp"

namespace FrameWork
{
	void Assets::Initialize(ID3D11Device* Device)
	{
		ImGuiIO& io = ImGui::GetIO();

		InterBlack14 = io.Fonts->AddFontFromMemoryCompressedTTF(InterBlack_compressed_data, InterBlack_compressed_size, 14);
		InterBold12 = io.Fonts->AddFontFromMemoryCompressedTTF(InterBold_compressed_data, InterBold_compressed_size, 12);
		InterMedium12 = io.Fonts->AddFontFromMemoryCompressedTTF(InterMedium_compressed_data, InterMedium_compressed_size, 12);
		InterMedium14 = io.Fonts->AddFontFromMemoryCompressedTTF(InterMedium_compressed_data, InterMedium_compressed_size, 14);
		InterMedium16 = io.Fonts->AddFontFromMemoryCompressedTTF(InterMedium_compressed_data, InterMedium_compressed_size, 16);

		D3DX11CreateShaderResourceViewFromMemory(Device, LogoRawBytes, sizeof(LogoRawBytes), NULL, NULL, &Logo, NULL);
	}
}