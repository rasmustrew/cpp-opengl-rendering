#include "modelStore.h"

#include <utility>

ModelReference ModelStore::LoadModel(const std::string& path) {
	if (this->PathToIndex.contains(path)) {
		size_t modelIndex = this->PathToIndex.find(path)->second;
		return ModelReference{ modelIndex };
	}

	Model loadedModel(path, this->TextureCache);
	size_t modelIndex = this->ModelCache.size();
	this->ModelCache.push_back(std::move(loadedModel));
	this->PathToIndex.emplace(path, modelIndex);
	return ModelReference{ modelIndex };
}

Model& ModelStore::GetModel(ModelReference& modelReference) {
	return this->ModelCache[modelReference.StoreIndex];
}