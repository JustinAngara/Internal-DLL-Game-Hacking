import { Link } from 'react-router-dom';
import styled from 'styled-components';
import { pipeline, serviceBySlug } from '../data/services.js';

const PipelineList = styled.ol`
  display: flex;
  flex-wrap: wrap;
  align-items: stretch;
  gap: var(--sp-3);

  @media (max-width: 52rem) {
    flex-direction: column;
  }
`;

const Step = styled.li`
  display: flex;
  align-items: stretch;
  gap: var(--sp-3);
  flex: 1 1 11rem;

  @media (max-width: 52rem) {
    flex-direction: column;
    align-items: stretch;
  }
`;

const Node = styled(Link)`
  flex: 1;
  display: flex;
  flex-direction: column;
  gap: var(--sp-2);
  padding: var(--sp-4);
  background: var(--ink-raised);
  border: 1px solid var(--line);
  border-radius: var(--radius);
  min-height: 100%;
  transition: border-color var(--dur) var(--ease),
    background-color var(--dur) var(--ease);

  &:hover {
    border-color: var(--bronze-dim);
    background: var(--ink-hover);
  }
`;

const StepIndex = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  color: var(--bronze);
  letter-spacing: 0.1em;
`;

const StepName = styled.span`
  font-family: var(--font-display);
  font-size: var(--text-md);
  font-weight: 500;
  color: var(--paper);
`;

const StepRole = styled.span`
  font-size: var(--text-sm);
  color: var(--paper-dim);
`;

const Connector = styled.span`
  align-self: center;
  color: var(--paper-faint);
  font-size: var(--text-md);

  @media (max-width: 52rem) {
    align-self: flex-start;
    padding-left: var(--sp-4);
    transform: rotate(90deg);
  }
`;

const Pipeline = () => (
  <PipelineList>
    {pipeline.map((slug, i) => {
      const s = serviceBySlug(slug);
      return (
        <Step key={slug}>
          <Node to={`/services/${s.slug}`}>
            <StepIndex>{s.index}</StepIndex>
            <StepName>{s.name}</StepName>
            <StepRole>{s.role}</StepRole>
          </Node>
          {i < pipeline.length - 1 && <Connector aria-hidden="true">→</Connector>}
        </Step>
      );
    })}
  </PipelineList>
);

export default Pipeline;
