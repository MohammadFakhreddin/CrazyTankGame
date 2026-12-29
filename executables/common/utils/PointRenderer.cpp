#include "PointRenderer.hpp"

#include "LogicalDevice.hpp"
#include "pipeline/PointPipeline.hpp"
#include "BedrockMath.hpp"
#include "BufferTracker.hpp"

namespace mfa
{

	//-------------------------------------------------------------------------------------------------

	PointRenderer::PointRenderer(std::shared_ptr<mfa::PointPipeline> pointPipeline)
		: _pointPipeline(std::move(pointPipeline))
	{
		using namespace mfa;

		std::vector<glm::vec3> vertices{ {0.0f, 0.0f, 0.0f} };
		std::vector<uint16_t> indices{ 0 };

		Alias const verticesAlias{ vertices.data(), vertices.size() };
		Alias const indicesAlias{ indices.data(), indices.size() };


		auto commandBuffer = RB::BeginSingleTimeCommand(
			LogicalDevice::GetVkDevice(),
			*LogicalDevice::GetGraphicCommandPool()
		);
		auto const vertexStageBuffer = RB::CreateStageBuffer(
			LogicalDevice::GetVkDevice(),
			LogicalDevice::GetPhysicalDevice(),
			verticesAlias.Len(),
			1
		);
		_vertexBuffer = RB::CreateVertexBuffer(
			LogicalDevice::GetVkDevice(),
			LogicalDevice::GetPhysicalDevice(),
			commandBuffer,
			*vertexStageBuffer->buffers[0],
			verticesAlias
		);
		auto const indexStageBuffer = RB::CreateStageBuffer(
			LogicalDevice::GetVkDevice(),
			LogicalDevice::GetPhysicalDevice(),
			indicesAlias.Len(),
			1
		);
		_indexBuffer = RB::CreateIndexBuffer(
			LogicalDevice::GetVkDevice(),
			LogicalDevice::GetPhysicalDevice(),
			commandBuffer,
			*indexStageBuffer->buffers[0],
			indicesAlias
		);
		RB::EndAndSubmitSingleTimeCommand(
			LogicalDevice::GetVkDevice(),
			*LogicalDevice::GetGraphicCommandPool(),
			LogicalDevice::GetGraphicQueue(),
			commandBuffer
		);

		_indexCount = indices.size();
	}

	//-------------------------------------------------------------------------------------------------

	void PointRenderer::Draw(
		mfa::RT::CommandRecordState& recordState,
		glm::vec3 const& position,
		glm::vec4 const& color,
		float pointSize
	) const
	{
		using namespace mfa;

		_pointPipeline->BindPipeline(recordState);

		glm::mat4 matrix = Math::Translate(position);

		_pointPipeline->SetPushConstants(
			recordState,
			PointPipeline::PushConstants{
				.model = matrix,
				.color = color,
				.pointSize = pointSize
			}
		);

		RB::BindIndexBuffer(
			recordState,
			*_indexBuffer,
			0,
			VK_INDEX_TYPE_UINT16
		);

		RB::BindVertexBuffer(
			recordState,
			*_vertexBuffer,
			0,
			0
		);

		RB::DrawIndexed(
			recordState,
			_indexCount
		);
	}

	//-------------------------------------------------------------------------------------------------

}