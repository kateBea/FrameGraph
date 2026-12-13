// MIT License

// Copyright (c) 2026 ケイト

// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:

// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.

// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.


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