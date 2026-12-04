#pragma once
#include <vector>
#include <unordered_map>

#include "model.h"

struct ModelReference {
	size_t StoreIndex;
};

//Stores models
//Is the main interface for model Loading so if an attempt is made to load an already stored model,
//it can refer it to the existing model instead, with a reference by path.
//Uses a plain vector for now for simplicity, 
//but as number of models grow we may need a custom solution
//probably a fixed size array and a free list, to avoid expensive vector moves. 
//We will probaly want to upgrade the TextureCache later as well to use a PathToIndex approach,
//to avoid searching the whole array every time.  
class ModelStore {
	std::vector<Texture> TextureCache;
	std::unordered_map<std::string, size_t> PathToIndex;
	std::vector<Model> ModelCache;
public:
	ModelReference LoadModel(const std::string& path);
	Model& GetModel(ModelReference& modelReference);
};