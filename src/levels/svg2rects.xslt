<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
                xmlns:s="http://www.w3.org/2000/svg" version="1.0">
  <xsl:output method="text" indent="yes"/>

  <xsl:template match="text()|@*">
    <xsl:apply-templates />
  </xsl:template>

  <xsl:template match="s:g/s:rect">
    x <xsl:value-of select="@x"/>
    y <xsl:value-of select="@y"/>
    width <xsl:value-of select="@width"/>
    height <xsl:value-of select="@height"/>
    style <xsl:value-of select="@style"/>
    <xsl:text>&#xa;</xsl:text>
    <xsl:value-of select="s:desc"/>
    mkrectangle
  </xsl:template>

</xsl:stylesheet>
