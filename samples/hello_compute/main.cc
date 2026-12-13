#include <iostream>

#include <framegraph/framegraph.hh>

int main(int, char**) {
    fg::FrameGraph frameGraph{};

    // Create passes
    struct ComputeData {
        rhi::FGBufferID mComputeBuffer{};
        rhi::FGPipelineID mPipeline{};

        std::size_t mNumbersCount{};
        std::size_t mGroupCount{};
    };

    // Dispatch compute workload
    auto &data{ frameGraph.GetOrCreate<ComputeData>() };
    frameGraph.AddTask( FGTask::Compute( "SimpleCompute" )
        .Writes( data.mComputeBuffer )
        .Executes( []( ComputeContext &ctx, core::Blackboard &blackboard ) {
            const auto &data{ blackboard.Get<ComputeData>() };
            struct ComputeParams {
                rhi::ShaderPointer mBufferIndex{};
                std::size_t mBufferSize{};
            } params{
                .mBufferIndex = ctx.GetAddress( data.mComputeBuffer ),
                .mBufferSize = data.mNumbersCount,
            };

            ctx.SetParameters( params );
            ctx.Bind( data.mPipeline );

            ctx.Dispatch( data.mGroupCount, 1, 1 );
        } ) );

        // Readback compute results
        auto &data{ frameGraph.GetOrCreate<ComputeData>() };
        frameGraph.AddTask( FGTask::Transfer( "SimpleCompute_Readback" )
            .CopyDestination( data.mReadbackBuffer )
            .CopySource( data.mComputeBuffer )
            .Executes( []( TransferContext &ctx, core::Blackboard &blackboard ) {
                const auto &data{ blackboard.Get<ComputeData>() };
                ctx.CopyBuffer( data.mComputeBuffer, data.mReadbackBuffer );
            } ) );
    
    // Build graph
    frameGraph.Compile();

    // Execute graph
    frameGraph.Execute();

    return 0;
}