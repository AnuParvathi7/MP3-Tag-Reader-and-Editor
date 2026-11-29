unsigned int endianess_conversion(unsigned int size)
{
    unsigned int size1 = ((size & 0x000000ff) << 24) | ((size & 0x0000ff00) << 8) | ((size & 0x00ff0000) >> 8) | ((size & 0xff000000) >> 24);
    return size1;
}