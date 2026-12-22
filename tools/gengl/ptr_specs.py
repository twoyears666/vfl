# SPDX-License-Identifier: Apache-2.0
# 关键指针参数的深拷贝规则：函数名 -> {参数名: 长度表达式}
# 长度表达式在 guest stub 里求值（C 表达式，可引用同一函数的其他参数）。
# 生成的代码会把指针指向的数据拷贝到 RPC payload，host 侧按同样布局解包。
PTR_SPECS = {
    # buffer 数据：size 参数
    'glBufferData':        {'data': 'size'},
    'glBufferSubData':     {'data': 'size'},
    'glNamedBufferData':   {'data': 'size'},
    'glNamedBufferSubData':{'data': 'size'},
    'glTexImage2D':        {'pixels': '0'},  # 复杂，先跳过
    'glTexSubImage2D':     {'pixels': '0'},
    # 字符串：以 NUL 结尾
    'glShaderSource':      {'string': 'STR'},
    'glBindAttribLocation':{'name': 'STR'},
    'glGetString':         {},  # 返回值特殊处理
    'glVertexAttribPointer': {'pointer': '0'},  # 客户端数组，先跳过
    # indices：count * type_size
    'glDrawElements':      {'indices': 'IDX_SIZE'},
}
