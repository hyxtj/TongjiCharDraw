#pragma once
#include <iostream>
using namespace std;

class Array
{
private:
    void throw_error(const char* hint = "内存申请失败")
    {
        cerr << hint << endl;
        exit(0);
    }

public:

    template <typename... Args>
    Array(Args... args)
    {
        // 获取参数包大小并转换为size_t数组
        auto num = sizeof...(args);
        size_t list[] = { args... };
        if (num > 16)
            this->throw_error("维数不能超过16");

        this->axisNum = num;
        this->issubmatrix = false;
        this->index = 0;
        this->nowAxis = 0;
        this->size = 1;
        for (size_t i = 0; i < num; i++)
        {
            this->shape[i] = list[i];
            this->size *= list[i];
        }

        if (this->size)
        {
            this->data = new(nothrow)int[this->size];
            if (nullptr == data)
                this->throw_error();
        }
        else
            data = nullptr;
    }

    Array()
    {

    }
    ~Array()
    {

    }

    template <typename... Args>
    Array at(Args... args)
    {
        // 获取参数包大小并转换为size_t数组
        auto num = sizeof...(args);
        size_t list[] = { args... };


        Array temp;
        temp.nowAxis = this->nowAxis + num;
        temp.axisNum = this->axisNum - num;
        temp.issubmatrix = true;
        for (size_t i = 0; i < temp.axisNum; i++)
            temp.shape[i] = this->shape[i + num];

        temp.size = this->size;
        temp.data = this->data;

        for (int i = 0; i < num; i++)
        {
            temp.size /= this->shape[i];
            temp.index += (int)temp.size * list[i];
        }
        return temp;
    }

    template <typename... Args>
    void reshape(Args... args)
    {
        // 获取参数包大小并转换为size_t数组
        auto num = sizeof...(args);
        size_t list[] = { (size_t)args... };

        size_t size_temp = 1;
        for (size_t i = 0; i < num; i++)
            size_temp *= list[i];

        if (size_temp != this->size)
            this->throw_error("维数不同，不能相互转换");
        for (size_t i = 0; i < 16ull; i++)
            this->shape[i] = (int)list[i];

        this->axisNum = (int)num;
    }

    int* get_content() { return data; }

    void set(int value) {
        this->data[index] = value;
    }

    Array operator[](int index)
    {
        // 在这里修改子矩阵的nowAxis的值以及其他有必要的值，以返回一个子矩阵

        Array subArray;
        subArray.issubmatrix = true;
        subArray.nowAxis = this->nowAxis + 1;
        subArray.axisNum = this->axisNum - 1;
        subArray.size = 1;
        subArray.data = this->data;

        for (int i = 0; i < subArray.axisNum; i++)
        {
            subArray.shape[i] = this->shape[i + 1];
            subArray.size *= subArray.shape[i];
        }
        subArray.index = (int)this->index + index * (int)subArray.size;

        return subArray;
    }

    Array& operator=(int data)
    {
        this->data[index] = data;
        return *this;
    }

    Array& operator=(const Array& temp)
    {
        this->axisNum = temp.axisNum;
        this->nowAxis = temp.nowAxis;
        this->size = temp.size;
        for (int i = 0; i < 16; i++)
            this->shape[i] = temp.shape[i];

        if (temp.issubmatrix)
        {
            this->issubmatrix = true;
            this->data = temp.data;
        }
        else
        {
            this->issubmatrix = false;
            this->data = new(nothrow) int[size];
            if (data == nullptr)
            {
                cerr << "内存申请失败，在矩阵赋值过程中" << endl;
                exit(1);
            }
            for (int i = 0; i < size; i++)
                this->data[i] = temp.data[i];
        }
        return *this;
    }

    Array operator+(const Array& temp)
    {
        if (temp.size != this->size)
            this->throw_error("出现形状不同的矩阵的赋值");

        Array result;
        result.axisNum = this->axisNum;
        result.nowAxis = 0;
        result.size = this->size;
        result.issubmatrix = false;
        for (int i = 0; i < 16; i++)
            result.shape[i] = this->shape[i];

        result.data = new int[result.size];
        result.index = 0;
        for (int i = 0; i < result.size; i++)
            result.data[i] = this->data[i] + temp.data[i];
        return result;
    }

    Array operator-(const Array& temp)
    {
        if (temp.size != this->size)
            this->throw_error("出现形状不同的矩阵的赋值");

        Array result;

        result.axisNum = this->axisNum;
        result.nowAxis = 0;
        result.size = this->size;
        result.issubmatrix = false;
        for (int i = 0; i < 16; i++)
            result.shape[i] = this->shape[i];

        result.data = new int[result.size];
        result.index = 0;
        for (int i = 0; i < result.size; i++)
            result.data[i] = this->data[i] - temp.data[i];
        return result;
    }

    Array operator*(const Array& temp)
    {
        if (temp.size != this->size)
            this->throw_error("出现形状不同的矩阵的赋值");

        Array result;

        result.axisNum = this->axisNum;
        result.nowAxis = 0;
        result.size = this->size;
        result.issubmatrix = false;
        for (int i = 0; i < 16; i++)
            result.shape[i] = this->shape[i];

        result.data = new int[result.size];
        result.index = 0;
        for (int i = 0; i < result.size; i++)
            result.data[i] = this->data[i] * temp.data[i];
        return result;
    }
    Array operator/(const Array& temp)
    {
        if (temp.size != this->size)
            this->throw_error("出现形状不同的矩阵的赋值");

        Array result;

        result.axisNum = this->axisNum;
        result.nowAxis = 0;
        result.size = this->size;
        result.issubmatrix = false;
        for (int i = 0; i < 16; i++)
            result.shape[i] = this->shape[i];

        result.data = new int[result.size];
        result.index = 0;
        for (int i = 0; i < result.size; i++)
            result.data[i] = this->data[i] / temp.data[i];
        return result;
    }

    Array operator+(int num)
    {
        Array result;

        result.axisNum = this->axisNum;
        result.nowAxis = 0;
        result.size = this->size;
        result.issubmatrix = false;
        for (int i = 0; i < 16; i++)
            result.shape[i] = this->shape[i];

        result.data = new int[result.size];
        result.index = 0;
        for (int i = 0; i < result.size; i++)
            result.data[i] = this->data[i] + num;
        return result;
    }
    Array operator-(int num)
    {
        Array result;

        result.axisNum = this->axisNum;
        result.nowAxis = 0;
        result.size = this->size;
        result.issubmatrix = false;
        for (int i = 0; i < 16; i++)
            result.shape[i] = this->shape[i];

        result.data = new int[result.size];
        result.index = 0;
        for (int i = 0; i < result.size; i++)
            result.data[i] = this->data[i] - num;
        return result;
    }

    Array operator*(int num)
    {
        Array result;

        result.axisNum = this->axisNum;
        result.nowAxis = 0;
        result.size = this->size;
        result.issubmatrix = false;
        for (int i = 0; i < 16; i++)
            result.shape[i] = this->shape[i];

        result.data = new int[result.size];
        result.index = 0;
        for (int i = 0; i < result.size; i++)
            result.data[i] = this->data[i] * num;
        return result;
    }

    Array operator/(int num)
    {
        Array result;

        result.axisNum = this->axisNum;
        result.nowAxis = 0;
        result.size = this->size;
        result.issubmatrix = false;
        for (int i = 0; i < 16; i++)
            result.shape[i] = this->shape[i];

        result.data = new int[result.size];
        result.index = 0;
        for (int i = 0; i < result.size; i++)
            result.data[i] = this->data[i] / num;
        return result;
    }

    operator int() { return data[index]; }

    int* data = nullptr;
    int index;
    int shape[16] = { 0 };
    int axisNum;
    int nowAxis;
    bool issubmatrix;
    size_t size;
};

