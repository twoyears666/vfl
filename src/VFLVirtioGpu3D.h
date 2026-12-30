/* SPDX-License-Identifier: Apache-2.0
 * 激活 VZ virtio-gpu 3D：替换 device 的 renderer 对象，让 VZ 协商 VIRTIO_GPU_F_VIRGL。
 */
#ifndef VFLVirtioGpu3D_h
#define VFLVirtioGpu3D_h

void VFLVirtioGpu3DStart(void);
void VFLVirtioGpu3DBind(void);

#endif
