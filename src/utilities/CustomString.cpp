#include "utilities/CustomString.h"
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <stdexcept>

void CustomString::copyFrom(const char* str) {
    if (!str) { len = 0; data = new char[1]{'\0'}; return; }
    len = static_cast<int>(std::strlen(str));
    data = new char[len + 1];
    std::memcpy(data, str, len);
    data[len] = '\0';
}
CustomString::CustomString() : data(nullptr), len(0) { copyFrom(""); }
CustomString::CustomString(const char* str) : data(nullptr), len(0) { copyFrom(str); }
CustomString::CustomString(const CustomString& other) : data(nullptr), len(0) { copyFrom(other.data); }
CustomString::CustomString(CustomString&& other) noexcept : data(other.data), len(other.len) { other.data = new char[1]{'\0'}; other.len = 0; }
CustomString::~CustomString() { delete[] data; }
CustomString& CustomString::operator=(const CustomString& other) { if (this != &other) { char* fresh=nullptr; int newLen=0; if(other.data){ newLen=other.len; fresh=new char[newLen+1]; std::memcpy(fresh, other.data, newLen+1);} else { fresh=new char[1]{'\0'}; } delete[] data; data=fresh; len=newLen; } return *this; }
CustomString& CustomString::operator=(CustomString&& other) noexcept { if(this!=&other){ delete[] data; data=other.data; len=other.len; other.data=new char[1]{'\0'}; other.len=0; } return *this; }
CustomString CustomString::operator+(const CustomString& other) const { char* temp = new char[len + other.len + 1]; std::memcpy(temp, data, len); std::memcpy(temp + len, other.data, other.len); temp[len + other.len] = '\0'; CustomString result(temp); delete[] temp; return result; }
CustomString CustomString::operator+(const char* str) const { return *this + CustomString(str); }
CustomString operator+(const char* lhs, const CustomString& rhs) { return CustomString(lhs) + rhs; }
CustomString& CustomString::operator+=(const CustomString& other) { *this = *this + other; return *this; }
bool CustomString::operator==(const CustomString& other) const { return std::strcmp(data, other.data) == 0; }
bool CustomString::operator!=(const CustomString& other) const { return !(*this == other); }
bool CustomString::operator<(const CustomString& other) const { return std::strcmp(data, other.data) < 0; }
bool CustomString::operator>(const CustomString& other) const { return std::strcmp(data, other.data) > 0; }
bool CustomString::operator<=(const CustomString& other) const { return !(*this > other); }
bool CustomString::operator>=(const CustomString& other) const { return !(*this < other); }
char& CustomString::operator[](int index) { if(index<0||index>=len) throw std::out_of_range("CustomString index out of range"); return data[index]; }
const char& CustomString::operator[](int index) const { if(index<0||index>=len) throw std::out_of_range("CustomString index out of range"); return data[index]; }
int CustomString::length() const { return len; }
bool CustomString::isEmpty() const { return len == 0; }
const char* CustomString::c_str() const { return data; }
void CustomString::toUpperCase() { for (int i = 0; i < len; ++i) data[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(data[i]))); }
void CustomString::toLowerCase() { for (int i = 0; i < len; ++i) data[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(data[i]))); }
void CustomString::trim() { int start=0; while(start<len && std::isspace(static_cast<unsigned char>(data[start]))) ++start; int end=len-1; while(end>=start && std::isspace(static_cast<unsigned char>(data[end]))) --end; int newLen=end-start+1; if(newLen<0) newLen=0; char* fresh=new char[newLen+1]; if(newLen>0) std::memcpy(fresh, data+start, newLen); fresh[newLen]='\0'; delete[] data; data=fresh; len=newLen; }
CustomString CustomString::substring(int start, int count) const { if(start<0||count<0||start>len) throw std::out_of_range("substring range invalid"); if(start+count>len) count=len-start; char* temp=new char[count+1]; std::memcpy(temp, data+start, count); temp[count]='\0'; CustomString result(temp); delete[] temp; return result; }
int CustomString::find(const CustomString& needle) const { if(needle.len==0) return 0; for(int i=0;i<=len-needle.len;++i) if(std::strncmp(data+i, needle.data, needle.len)==0) return i; return -1; }
CustomString CustomString::replace(const CustomString& from, const CustomString& to) const { int pos=find(from); if(pos<0) return *this; return substring(0,pos) + to + substring(pos+from.len, len-pos-from.len); }
bool CustomString::contains(const CustomString& needle) const { return find(needle) >= 0; }
bool CustomString::startsWith(const CustomString& prefix) const { return prefix.len <= len && std::strncmp(data, prefix.data, prefix.len)==0; }
bool CustomString::endsWith(const CustomString& suffix) const { return suffix.len <= len && std::strncmp(data + len - suffix.len, suffix.data, suffix.len)==0; }
int CustomString::toInt() const { return std::atoi(data); }
double CustomString::toDouble() const { return std::atof(data); }
std::ostream& operator<<(std::ostream& out, const CustomString& str) { return out << str.data; }
std::istream& operator>>(std::istream& in, CustomString& str) { char buffer[2048]; in >> buffer; str = CustomString(buffer); return in; }
QDebug operator<<(QDebug debug, const CustomString& str) { debug << str.data; return debug; }
