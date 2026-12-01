#version 330 core
out vec4 TextureOut; //Передаём FragColor наружу(FragColor будет vec4, т.к RGBA)

//uniform vec4 ourColor; //Юниформа переменная
in vec2 TexCoord; //Координаты нашей текстуры

uniform sampler2D Texture; //sampler2D встроенный тип данных для текстур. Мы загружаем картинку сюда, а в шейдере обрабатываем

void main() {
	TextureOut = texture(Texture, TexCoord); //Для получения цвета текстуры используется встроенная функция texture()
	//В качестве первого аргумента принимает нашу картинку, а во втором по координатам из texCoord
};