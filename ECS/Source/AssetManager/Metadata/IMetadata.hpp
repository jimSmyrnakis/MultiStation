#pragma once
#include <string>
#include "../../Serialization/ISerialize.hpp"
namespace MultiStation {

#define DECLARE_METADATA_TYPE(Type) \
	static const char* GetType() noexcept { return #Type; }

	// each one inherit from here should implement a static method called GetType
	// otherwise registration doesn't work
	class IMetadata   {

	public:

		IMetadata(void) noexcept = default;

		virtual ~IMetadata(void) noexcept = default;

		

		virtual bool Serialize(IArchiveWriter& writer) noexcept = 0;

		virtual bool Deserialize(IArchiveReader& reader) noexcept = 0;

		DECLARE_METADATA_TYPE(IMetadata);

	protected:
		std::string type;

	};















	class IMetadataSerializer : public ISerialize {

	private:

		/**
		 * @brief Constructs an IMetadataSerializer object.
		 */
		IMetadataSerializer(void) noexcept = default;

		/**
		 * @brief Destroys the IMetadataSerializer object.
		 */
		virtual ~IMetadataSerializer(void) noexcept = default;

	public:


		bool Serialize(void* ref, IArchiveWriter* archive) override;

		bool Deserialize(void* ref, IArchiveReader* archive) override;


		static IMetadataSerializer& GetInstance(void) noexcept;
	};



}
