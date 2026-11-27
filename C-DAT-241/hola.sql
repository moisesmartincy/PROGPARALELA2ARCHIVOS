-- ==========================
-- ZONA Y CALLE
-- ==========================
CREATE TABLE Zona (
    id_zona VARCHAR(20) NOT NULL,
    nombre VARCHAR(100),
    PRIMARY KEY (id_zona)
);

CREATE TABLE Calle (
    id_calle VARCHAR(20) NOT NULL,
    nombre VARCHAR(100),
    id_zona VARCHAR(20),
    PRIMARY KEY (id_calle),
    CONSTRAINT fk_calle_zona FOREIGN KEY (id_zona) REFERENCES Zona(id_zona)
);
31232
-- ==========================
-- OBRA Y DOCUMENTOS
-- ==========================
CREATE TABLE Obra_municipal (
    id_obra VARCHAR(20) NOT NULL,
    tipo VARCHAR(100),
    presupuesto VARCHAR(100),
    fecha_ini DATE,
    fecha_fin DATE,
    id_calle VARCHAR(20),
    PRIMARY KEY (id_obra),
    CONSTRAINT fk_obra_calle FOREIGN KEY (id_calle) REFERENCES Calle(id_calle)
);
----
CREATE TABLE Documento (
    id_documento VARCHAR(20) NOT NULL,
    id_obra VARCHAR(20),
    PRIMARY KEY (id_documento),
    CONSTRAINT fk_doc_obra FOREIGN KEY (id_obra) REFERENCES Obra_municipal(id_obra)
);
----
CREATE TABLE Plano (
    id_documento VARCHAR(20) NOT NULL,
    detalle VARCHAR(100),
    PRIMARY KEY (id_documento),
    CONSTRAINT fk_plano_doc FOREIGN KEY (id_documento) REFERENCES Documento(id_documento)
);
----
CREATE TABLE Permiso (
    id_documento VARCHAR(20) NOT NULL,
    PRIMARY KEY (id_documento),
    CONSTRAINT fk_permiso_doc FOREIGN KEY (id_documento) REFERENCES Documento(id_documento)
);
----
CREATE TABLE Contrato (
    id_documento VARCHAR(20) NOT NULL,
    presupuesto VARCHAR(100),
    fecha_ini DATE,
    fecha_fin DATE,
    PRIMARY KEY (id_documento),
    CONSTRAINT fk_contrato_doc FOREIGN KEY (id_documento) REFERENCES Documento(id_documento)
);
----

-- ==========================
-- CRONOGRAMA Y ACTIVIDAD
-- ==========================
CREATE TABLE Cronograma (
    id_cronograma VARCHAR(20) NOT NULL,
    id_obra VARCHAR(20),
    PRIMARY KEY (id_cronograma),
    CONSTRAINT fk_crono_obra FOREIGN KEY (id_obra) REFERENCES Obra_municipal(id_obra)
);
-----

CREATE TABLE Actividad (
    id_actividad VARCHAR(20) NOT NULL,
    imagen VARCHAR(100),
    descripcion VARCHAR(100),
    comentario VARCHAR(100),
    id_cronograma VARCHAR(20),
    PRIMARY KEY (id_actividad),
    CONSTRAINT fk_actividad_crono FOREIGN KEY (id_cronograma) REFERENCES Cronograma(id_cronograma)
);

------

-- ==========================
-- GEO Y NOTIFICACION
-- ==========================
CREATE TABLE Informacion_georeferencial (
    id_geo VARCHAR(20) NOT NULL,
    latitud VARCHAR(100),
    longitud VARCHAR(100),
    id_obra VARCHAR(20),
    PRIMARY KEY (id_geo),
    CONSTRAINT fk_geo_obra FOREIGN KEY (id_obra) REFERENCES Obra_municipal(id_obra)
);
----

CREATE TABLE Notificacion (
    id_noti VARCHAR(20) NOT NULL,
    descripcion VARCHAR(100),
    id_obra VARCHAR(20),
    PRIMARY KEY (id_noti),
    CONSTRAINT fk_noti_obra FOREIGN KEY (id_obra) REFERENCES Obra_municipal(id_obra)
);
----

-- ==========================
-- PERSONAS Y ROLES
-- ==========================
CREATE TABLE Persona (
    id_persona VARCHAR(20) NOT NULL,
    paterno VARCHAR(100),
    materno VARCHAR(100),
    nombres VARCHAR(100),
    genero VARCHAR(100),
    PRIMARY KEY (id_persona)
);
----

CREATE TABLE Administrador (
    id_persona VARCHAR(20) NOT NULL,
    nombre_usuario VARCHAR(100),
    PRIMARY KEY (id_persona),
    CONSTRAINT fk_admin_persona FOREIGN KEY (id_persona) REFERENCES Persona(id_persona)
);
----

CREATE TABLE Junta_vecinal (
    id_junta VARCHAR(20) NOT NULL,
    id_zona VARCHAR(20),
    PRIMARY KEY (id_junta),
    CONSTRAINT fk_junta_zona FOREIGN KEY (id_zona) REFERENCES Zona(id_zona)
);
----

CREATE TABLE Usuario (
    id_persona VARCHAR(20) NOT NULL,
    nombre_usuario VARCHAR(100),
    id_junta VARCHAR(20),
    PRIMARY KEY (id_persona),
    CONSTRAINT fk_usuario_persona FOREIGN KEY (id_persona) REFERENCES Persona(id_persona),
    CONSTRAINT fk_usuario_junta FOREIGN KEY (id_junta) REFERENCES Junta_vecinal(id_junta)
);
-----

CREATE TABLE Tecnico (
    id_persona VARCHAR(20) NOT NULL,
    estado VARCHAR(100),
    PRIMARY KEY (id_persona),
    CONSTRAINT fk_tecnico_persona FOREIGN KEY (id_persona) REFERENCES Persona(id_persona)
);
-----


CREATE TABLE Dirigente (
    id_persona VARCHAR(20) NOT NULL,
    estado VARCHAR(100),
    id_junta VARCHAR(20),
    PRIMARY KEY (id_persona),
    CONSTRAINT fk_dirigente_persona FOREIGN KEY (id_persona) REFERENCES Persona(id_persona),
    CONSTRAINT fk_dirigente_junta FOREIGN KEY (id_junta) REFERENCES Junta_vecinal(id_junta)
);
----

-- ==========================
-- RECLAMO Y PROBLEMA
-- ==========================
CREATE TABLE Reclamo (
    id_reclamo VARCHAR(20) NOT NULL,
    descripcion VARCHAR(100),
    titulo VARCHAR(100),
    PRIMARY KEY (id_reclamo)
);
----

CREATE TABLE Problema (
    id_problema VARCHAR(20) NOT NULL,
    descripcion VARCHAR(100),
    evidencia VARCHAR(100),
    PRIMARY KEY (id_problema)
);
----

-- ==========================
-- TABLAS DE RELACION
-- ==========================
CREATE TABLE Notifica_a (
    id_actividad VARCHAR(20) NOT NULL,
    id_noti VARCHAR(20) NOT NULL,
    id_persona VARCHAR(20) NOT NULL,
    PRIMARY KEY (id_actividad, id_noti, id_persona),
    CONSTRAINT fk_na_actividad FOREIGN KEY (id_actividad) REFERENCES Actividad(id_actividad),
    CONSTRAINT fk_na_noti FOREIGN KEY (id_noti) REFERENCES Notificacion(id_noti),
    CONSTRAINT fk_na_persona FOREIGN KEY (id_persona) REFERENCES Persona(id_persona)
);
----

CREATE TABLE Notifica_p (
    id_noti VARCHAR(20) NOT NULL,
    id_problema VARCHAR(20) NOT NULL,
    id_persona VARCHAR(20) NOT NULL,
    PRIMARY KEY (id_noti, id_problema, id_persona),
    CONSTRAINT fk_np_noti FOREIGN KEY (id_noti) REFERENCES Notificacion(id_noti),
    CONSTRAINT fk_np_problema FOREIGN KEY (id_problema) REFERENCES Problema(id_problema),
    CONSTRAINT fk_np_persona FOREIGN KEY (id_persona) REFERENCES Persona(id_persona)
);
------

CREATE TABLE Realiza (
    id_obra VARCHAR(20) NOT NULL,
    id_reclamo VARCHAR(20) NOT NULL,
    id_persona VARCHAR(20) NOT NULL,
    PRIMARY KEY (id_obra, id_reclamo, id_persona),
    CONSTRAINT fk_realiza_obra FOREIGN KEY (id_obra) REFERENCES Obra_municipal(id_obra),
    CONSTRAINT fk_realiza_reclamo FOREIGN KEY (id_reclamo) REFERENCES Reclamo(id_reclamo),
    CONSTRAINT fk_realiza_persona FOREIGN KEY (id_persona) REFERENCES Persona(id_persona)
);
------

CREATE TABLE Reporta (
    id_problema VARCHAR(20) NOT NULL,
    id_persona VARCHAR(20) NOT NULL,
    id_obra VARCHAR(20) NOT NULL,
    fotografia VARCHAR(100),
    PRIMARY KEY (id_problema, id_persona, id_obra),
    CONSTRAINT fk_reporta_problema FOREIGN KEY (id_problema) REFERENCES Problema(id_problema),
    CONSTRAINT fk_reporta_persona FOREIGN KEY (id_persona) REFERENCES Persona(id_persona),
    CONSTRAINT fk_reporta_obra FOREIGN KEY (id_obra) REFERENCES Obra_municipal(id_obra)
);
-----
